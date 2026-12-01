import { Game } from '../../core/Game.js';
import { Command } from '../../core/Command.js';
import { Color } from '../../core/Color.js';
import { Note, Scale } from '../../core/audio/Note.js';
import { SystemSound } from '../../core/audio/SystemSound.js';
import { Audio } from '../../core/audio/Audio.js';
import { ProgressBar } from '../../core/graphics/ProgressBar.js';
import { WidgetState } from '../../core/graphics/WidgetState.js';

const TOTAL_LEVELS = 21;
const TOTAL_RANKS = 3;
const MAX_REPEAT = 3;
const TONE_RELEASE = 0.05;
const START_DURATION = 0.4;
const END_DURATION = 0.15;
const INPUT_TIMEOUT = 5.0;
const PROGRESS_DURATION = 3.0;
const TONE_CHANNEL = Audio.CHANNELS - 1;

const FAIL_NOTE = Note.C2;
const FAIL_DURATION = 0.4;

const SimonStage = Object.freeze({
	PROGRESS: 'PROGRESS',
	PLAYBACK: 'PLAYBACK',
	INPUT: 'INPUT',
	LEVEL_FAIL: 'LEVEL_FAIL',
	COMPLETE: 'COMPLETE',
});

const Scales = [
	Scale.MAJOR,
	Scale.MINOR,
	Scale.ARABIC,
	Scale.CHINESE,
	Scale.SCARY,
	Scale.CHROMATIC,
];

function noteIndexForColor(color) {
	if (color === Color.RED) return 0;
	if (color === Color.GREEN) return 1;
	if (color === Color.BLUE) return 2;
	if (color === Color.YELLOW) return 3;
	return -1;
}

const BRONZE = 0xA85C32;
const SILVER = 0xC0C0C0;
const GOLD = 0xFFAA00;

const LEVELS_PER_RANK = TOTAL_LEVELS / TOTAL_RANKS;
const RANK_SEGMENTS = [
	...new Array(LEVELS_PER_RANK).fill(BRONZE),
	...new Array(LEVELS_PER_RANK).fill(SILVER),
	...new Array(LEVELS_PER_RANK).fill(GOLD),
];

export class Simon extends Game {
	constructor(system) {
		super('Simon', system);
		this.sequence = new Array(TOTAL_LEVELS).fill(0);
		this.progressBar = new ProgressBar(this, 0, this.resolution, 1.0, false, 0x000000, Color.YELLOW, 0x000000, 1.0, 1.0, RANK_SEGMENTS);
		this.progressBar.blend = true;
		this.level = 1;
		this.rank = 1;
		this.stage = SimonStage.PLAYBACK;
		this.step = 1;
		this.inputStartTime = 0.0;
		this.inputColor = 0;
		this.noteSetIndex = 0;
		this.aHeld = false;
		this.bHeld = false;
		this.cHeld = false;
		this.dHeld = false;
		this._startLevel();
	}

	get entryDuration() {
		return START_DURATION + (END_DURATION - START_DURATION) * (this.level - 1) / (TOTAL_LEVELS - 1);
	}

	noteForColor(color) {
		const index = noteIndexForColor(color);
		if (index === -1) {
			return null;
		}
		return Scales[this.noteSetIndex][index];
	}

	buildStage() {
		if (this.time > 0) {
			return;
		}
		let runColor = null;
		let runLength = 0;
		for (let i = 0; i < TOTAL_LEVELS; i++) {
			let color;
			do {
				const r = Math.floor(this.system.random() * 4);
				if (r === 0) {
					color = Color.RED;
				} else if (r === 1) {
					color = Color.GREEN;
				} else if (r === 2) {
					color = Color.BLUE;
				} else {
					color = Color.YELLOW;
				}
			} while (color === runColor && runLength >= MAX_REPEAT);
			if (color === runColor) {
				runLength += 1;
			} else {
				runColor = color;
				runLength = 1;
			}
			this.sequence[i] = color;
		}
	}

	_display(color) {
		const section = Math.floor(this.resolution / 4);
		for (let i = 0; i < section; i++) {
			this.pixels[i] = Color.DARK_RED;
			this.pixels[i + section] = Color.DARK_GREEN;
			this.pixels[i + 2 * section] = Color.DARK_BLUE;
			this.pixels[i + 3 * section] = Color.DARK_YELLOW;
		}

		if (color === 0) {
			return;
		}

		let start;
		if (color === Color.RED) {
			start = 0;
		} else if (color === Color.GREEN) {
			start = section;
		} else if (color === Color.BLUE) {
			start = 2 * section;
		} else if (color === Color.YELLOW) {
			start = 3 * section;
		} else {
			return;
		}

		for (let i = start; i < start + section; i++) {
			this.pixels[i] = color;
		}
	}

	_startLevel() {
		this.stage = SimonStage.PROGRESS;
		this.inputStartTime = 0.0;
		this.inputColor = 0;
		this.playLevel();
		this.progressBar.value = this.level / TOTAL_LEVELS;
		this.progressBar.fadeIn();
	}

	loop() {
		super.loop();
		if (this.delayTime > 0.0) {
			return;
		}

		if (this.stage === SimonStage.PROGRESS) {
			if (this.levelTime >= 1.0) {
				this._display(0);
			}
			if (this.progressBar.state === WidgetState.ON && this.levelTime >= PROGRESS_DURATION - this.progressBar.fadeOutDuration) {
				this.progressBar.fadeOut();
			}
			if (this.progressBar.state === WidgetState.OFF) {
				this.stage = SimonStage.PLAYBACK;
				this.step = 0;
				this.playLevel();
				this._display(0);
				return;
			}
			if (this.progressBar.state === WidgetState.ON) {
				this.progressBar.render();
			} else {
				this.progressBar.update();
			}
		} else if (this.stage === SimonStage.PLAYBACK) {
			const entryDuration = this.entryDuration;
			const playbackDuration = this.level * entryDuration;
			if (this.levelTime >= playbackDuration) {
				this._display(0);
				this.stage = SimonStage.INPUT;
				this.step = 1;
				this.inputStartTime = this.levelTime;
				return;
			}

			const step = Math.floor(this.levelTime / entryDuration) + 1;
			if (step !== this.step) {
				this.step = step;
				const col = this.sequence[step - 1];
				this._display(col);
				this.audio.playSynthCustom('SQUARE', Note.frequency(this.noteForColor(col)), entryDuration * 0.9, 0, 0, 1.0, 0);
			}
		} else if (this.stage === SimonStage.INPUT) {
			if (this.levelTime - this.inputStartTime > INPUT_TIMEOUT) {
				this.audio.playSynthCustom('SAWTOOTH', Note.frequency(FAIL_NOTE), FAIL_DURATION, 0, 0, 1.0, TONE_RELEASE);
				this.delay(1.0);
				this.stage = SimonStage.LEVEL_FAIL;
			}
		} else if (this.stage === SimonStage.LEVEL_FAIL) {
			this._startLevel();
		}
	}

	handleInput(padId, event) {
		switch (event.command) {
			case Command.A_PRESS: this.aHeld = true; break;
			case Command.A_RELEASE: this.aHeld = false; break;
			case Command.B_PRESS: this.bHeld = true; break;
			case Command.B_RELEASE: this.bHeld = false; break;
			case Command.C_PRESS: this.cHeld = true; break;
			case Command.C_RELEASE: this.cHeld = false; break;
			case Command.D_PRESS: this.dHeld = true; break;
			case Command.D_RELEASE: this.dHeld = false; break;
		}

		if (this.stage === SimonStage.PROGRESS) {
			if ((event.command === Command.A_PRESS || event.command === Command.B_PRESS) && this.aHeld && this.bHeld) {
				this.noteSetIndex = (this.noteSetIndex + Scales.length - 1) % Scales.length;
			} else if ((event.command === Command.C_PRESS || event.command === Command.D_PRESS) && this.cHeld && this.dHeld) {
				this.noteSetIndex = (this.noteSetIndex + 1) % Scales.length;
			}
			return;
		}

		if (this.stage !== SimonStage.INPUT) {
			return;
		}

		let color;
		let pressed;
		switch (event.command) {
			case Command.A_PRESS: color = Color.RED; pressed = true; break;
			case Command.A_RELEASE: color = Color.RED; pressed = false; break;
			case Command.B_PRESS: color = Color.GREEN; pressed = true; break;
			case Command.B_RELEASE: color = Color.GREEN; pressed = false; break;
			case Command.C_PRESS: color = Color.BLUE; pressed = true; break;
			case Command.C_RELEASE: color = Color.BLUE; pressed = false; break;
			case Command.D_PRESS: color = Color.YELLOW; pressed = true; break;
			case Command.D_RELEASE: color = Color.YELLOW; pressed = false; break;
			default: return;
		}

		if (pressed) {
			if (this.inputColor !== 0) {
				return;
			}
			const expected = this.sequence[this.step - 1];
			if (color !== expected) {
				this.audio.playSynthCustom('SAWTOOTH', Note.frequency(FAIL_NOTE), FAIL_DURATION, 0, 0, 1.0, TONE_RELEASE);
				this.delay(1.0);
				this.stage = SimonStage.LEVEL_FAIL;
				return;
			}
			this.inputColor = color;
			this._display(color);
			this.audio.playSynthCustom('SQUARE', Note.frequency(this.noteForColor(color)), null, 0, 0, 1.0, 0, null, null, null, null, null, null, null, null, null, TONE_CHANNEL);
			return;
		}

		if (color !== this.inputColor) {
			return;
		}
		this.audio.noteOff(TONE_CHANNEL);
		this._display(0);
		if (this.step === this.level) {
			this.nextLevel();
			let rankUp = false;
			if (this.level % 7 === 1) {
				this.rank += 1;
				rankUp = true;
			}
			if (this.level > TOTAL_LEVELS) {
				this.stage = SimonStage.COMPLETE;
				this.clear();
				this.audio.play(SystemSound.CHEERING);
			} else {
				if (rankUp) {
					this.audio.play(SystemSound.CHEERING);
				}
				this._startLevel();
			}
		} else {
			this.step += 1;
			this.inputColor = 0;
		}
	}
}
