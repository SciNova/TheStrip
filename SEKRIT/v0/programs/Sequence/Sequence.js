import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Command } from '../../core/Command.js';
import { Color } from '../../core/Color.js';
import { Note, Scale } from '../../core/audio/Note.js';
import { SystemSound, SystemSample } from '../../core/audio/SystemSound.js';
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

const COLOR_LIST = [Color.RED, Color.GREEN, Color.BLUE, Color.YELLOW];
const DARK_COLOR_LIST = [Color.DARK_RED, Color.DARK_GREEN, Color.DARK_BLUE, Color.DARK_YELLOW];
const PRESS_LIST = [Command.A_PRESS, Command.B_PRESS, Command.C_PRESS, Command.D_PRESS];
const RELEASE_LIST = [Command.A_RELEASE, Command.B_RELEASE, Command.C_RELEASE, Command.D_RELEASE];

const SimonStage = Object.freeze({
	SELECT: 'SELECT',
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
	return COLOR_LIST.indexOf(color);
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

export class Sequence extends Game {
	constructor(system) {
		super('Sequence', system);
		this.id = Library.AppID.SEQUENCE;
		this.init();
	}

	init() {
		super.init();
		this.sequence = new Array(TOTAL_LEVELS).fill(0);
		this.progressBar = new ProgressBar(this, 0, this.resolution, 1.0, false, 0x000000, Color.YELLOW, 0x000000, 1.0, 1.0, RANK_SEGMENTS);
		this.progressBar.blend = true;
		this.level = 1;
		this.rank = 1;
		this.step = 1;
		this.inputStartTime = 0.0;
		this.inputColor = 0;
		this.noteSetIndex = 0;
		this.colors = 4;
		this.selected = 0;
		this.built = false;
		this.stage = SimonStage.SELECT;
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
		if (this.built) {
			return;
		}
		if (this.stage === SimonStage.SELECT) {
			return;
		}
		this.built = true;
		let runColor = null;
		let runLength = 0;
		for (let i = 0; i < TOTAL_LEVELS; i++) {
			let color;
			do {
				color = COLOR_LIST[Math.floor(this.system.random() * this.colors)];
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
		const section = Math.floor(this.resolution / this.colors);
		for (let idx = 0; idx < this.colors; idx++) {
			for (let i = idx * section; i < (idx + 1) * section; i++) {
				this.pixels[i] = DARK_COLOR_LIST[idx];
			}
		}

		if (color === 0) {
			return;
		}

		const idx = COLOR_LIST.indexOf(color);
		if (idx === -1) {
			return;
		}
		const start = idx * section;
		for (let i = start; i < start + section; i++) {
			this.pixels[i] = color;
		}
	}

	_renderSelect() {
		const unit = Math.floor(this.resolution / 7);
		const leftPad = Math.floor((this.resolution - 7 * unit) / 2);
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = 0x000000;
		}
		this._drawSelectEntry(leftPad + 1 * unit, 2 * unit, 4, this.selected === 0);
		this._drawSelectEntry(leftPad + 4 * unit, 2 * unit, 3, this.selected === 1);
	}

	_drawSelectEntry(x, w, count, selected) {
		const base = Math.floor(w / count);
		const rem = w - base * count;
		let cx = x;
		for (let i = 0; i < count; i++) {
			const cw = base + (i < rem ? 1 : 0);
			const c = selected ? COLOR_LIST[i] : DARK_COLOR_LIST[i];
			for (let px = cx; px < cx + cw; px++) {
				this.pixels[px] = c;
			}
			cx += cw;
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

		if (this.stage === SimonStage.SELECT) {
			this._renderSelect();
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
				this.audio.playNote(this.noteForColor(col), 'SQUARE', entryDuration * 0.9, 0, 0, 1.0, 0);
			}
		} else if (this.stage === SimonStage.INPUT) {
			if (this.levelTime - this.inputStartTime > INPUT_TIMEOUT) {
				this.audio.playNote(FAIL_NOTE, 'SAWTOOTH', FAIL_DURATION, 0, 0, 1.0, TONE_RELEASE);
				this.delay(1.0);
				this.stage = SimonStage.LEVEL_FAIL;
			}
		} else if (this.stage === SimonStage.LEVEL_FAIL) {
			this._startLevel();
		}
	}

	handleInput(pad, command) {
		if (command === Command.PREV_SHORT_PRESS) {
			this.noteSetIndex = (this.noteSetIndex + Scales.length - 1) % Scales.length;
			return;
		}
		if (command === Command.NEXT_SHORT_PRESS) {
			this.noteSetIndex = (this.noteSetIndex + 1) % Scales.length;
			return;
		}

		if (this.stage === SimonStage.SELECT) {
			if (command === Command.A_PRESS || command === Command.B_PRESS ||
			    command === Command.LEFT_PRESS || command === Command.RIGHT_PRESS ||
			    command === Command.UP_PRESS || command === Command.DOWN_PRESS) {
				this.selected = 1 - this.selected;
			} else if (command === Command.C_PRESS || command === Command.D_PRESS ||
			           command === Command.FIRE_PRESS || command === Command.FIRE2_PRESS) {
				this.colors = this.selected === 0 ? 4 : 3;
				this.stage = SimonStage.PROGRESS;
				this._startLevel();
			}
			return;
		}

		if (this.stage !== SimonStage.INPUT) {
			return;
		}

		const pressIdx = PRESS_LIST.indexOf(command);
		let color;
		let pressed;
		if (pressIdx !== -1) {
			color = COLOR_LIST[pressIdx];
			pressed = true;
		} else {
			const releaseIdx = RELEASE_LIST.indexOf(command);
			if (releaseIdx === -1) {
				return;
			}
			color = COLOR_LIST[releaseIdx];
			pressed = false;
		}

		if (pressed) {
			if (this.inputColor !== 0) {
				return;
			}
			const expected = this.sequence[this.step - 1];
			if (color !== expected) {
				this.audio.playNote(FAIL_NOTE, 'SAWTOOTH', FAIL_DURATION, 0, 0, 1.0, TONE_RELEASE);
				this.delay(1.0);
				this.stage = SimonStage.LEVEL_FAIL;
				return;
			}
			this.inputColor = color;
			this._display(color);
			this.audio.playNote(this.noteForColor(color), 'SQUARE', null, 0, 0, 1.0, 0, null, null, null, null, null, null, TONE_CHANNEL);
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
				this.audio.playSample(SystemSample.CHEERING);
			} else {
				if (rankUp) {
					this.audio.playSample(SystemSample.CHEERING);
				}
				this._startLevel();
			}
		} else {
			this.step += 1;
			this.inputColor = 0;
		}
	}
}