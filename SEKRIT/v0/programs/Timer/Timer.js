import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Command } from '../../core/Command.js';
import { Color } from '../../core/Color.js';
import { Square } from '../../core/graphics/Square.js';
import { EdgeMode } from '../../core/graphics/EdgeMode.js';
import { ProgressBar } from '../../core/graphics/ProgressBar.js';

function digitPattern(zeroIndices) {
	const pattern = new Array(21).fill(Color.WHITE);
	for (const i of zeroIndices) {
		pattern[i] = 0;
	}
	return pattern;
}

const DIGIT_PATTERNS = [
	digitPattern([]),
	digitPattern([10]),
	digitPattern([4, 16]),
	digitPattern([4, 10, 16]),
	digitPattern([3, 5, 15, 17]),
	digitPattern([3, 5, 10, 15, 17]),
	digitPattern([1, 3, 5, 14, 16, 18]),
	digitPattern([1, 3, 5, 10, 14, 16, 18]),
	digitPattern([1, 3, 5, 7, 13, 15, 17, 19]),
	digitPattern([1, 3, 5, 7, 10, 13, 15, 17, 19]),
];

const TimerState = Object.freeze({
	SETUP: 'SETUP',
	RUNNING: 'RUNNING',
	PAUSED: 'PAUSED',
	ALARM: 'ALARM',
});

const MAX_MINUTES = 99;
const ALARM_BEEP_COUNT = 3;
const ALARM_BEEP_DURATION = 0.15;
const ALARM_BEEP_GAP = 0.15;
const ALARM_BEEP_FREQUENCY = 1800;

export class Timer extends Game {
	static DIGIT_FACE_SIZE = 21;
	static DIGIT_COUNT = 2;

	constructor(system) {
		super('Timer', system);
		this.id = Library.AppID.TIMER;
		this.init();
		this.updateDisplay();
	}

	init() {
		super.init();
		this.cubes = [];
		for (let i = 0; i < Timer.DIGIT_COUNT; i++) {
			this.cubes.push(new Square(this, DIGIT_PATTERNS));
		}
		this.digitAreaWidth = Math.floor(this.resolution / 2);
		this.progressBar = new ProgressBar(this, this.digitAreaWidth, this.resolution - this.digitAreaWidth,
			1.0, false, Color.DARK_BLUE, Color.CYAN, Color.DARK_BLUE);

		this.state = TimerState.SETUP;
		this.totalMinutes = 0;
		this.totalSeconds = 0;
		this.remainingSeconds = 0;
		this.alarmTime = 0.0;
		this.alarmBeepsPlayed = 0;
	}

	setDigit(cubeIdx, digit) {
		this.cubes[cubeIdx].rotation = digit / 10.0;
		this.cubes[cubeIdx].update();
	}

	updateDisplay() {
		const isLive = this.state === TimerState.RUNNING || this.state === TimerState.PAUSED;
		const minutesToShow = isLive ? Math.ceil(this.remainingSeconds / 60) : this.totalMinutes;
		this.setDigit(0, Math.floor(minutesToShow / 10));
		this.setDigit(1, minutesToShow % 10);
	}

	_armFromTotalMinutes() {
		this.totalSeconds = this.totalMinutes * 60;
		this.remainingSeconds = this.totalSeconds;
	}

	_adjustMinutes(delta) {
		this.totalMinutes = Math.max(0, Math.min(MAX_MINUTES, this.totalMinutes + delta));
		if (this.state === TimerState.PAUSED) {
			this._armFromTotalMinutes();
		}
	}

	_enterAlarm() {
		this.state = TimerState.ALARM;
		this.alarmTime = 0.0;
		this.alarmBeepsPlayed = 0;
	}

	loop() {
		super.loop();
		const dt = this.clock.delta;

		if (this.state === TimerState.RUNNING) {
			this.remainingSeconds -= dt;
			if (this.remainingSeconds <= 0) {
				this.remainingSeconds = 0;
				this._enterAlarm();
			}
		} else if (this.state === TimerState.ALARM) {
			this.alarmTime += dt;
			const beepSlot = ALARM_BEEP_DURATION + ALARM_BEEP_GAP;
			if (this.alarmBeepsPlayed < ALARM_BEEP_COUNT && this.alarmTime >= this.alarmBeepsPlayed * beepSlot) {
				this.audio.playCustom(ALARM_BEEP_FREQUENCY, 'SQUARE', ALARM_BEEP_DURATION, 0.0, 0.0, 1.0, 0.02);
				this.alarmBeepsPlayed++;
			}
			if (this.alarmBeepsPlayed >= ALARM_BEEP_COUNT && this.alarmTime >= ALARM_BEEP_COUNT * beepSlot) {
				this.state = TimerState.SETUP;
			}
		}

		this.updateDisplay();

		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = Color.DARK_BLUE;
		}

		const faceSize = Timer.DIGIT_FACE_SIZE;
		const n = Timer.DIGIT_COUNT;
		const available = Math.max(0, this.digitAreaWidth - n * faceSize);
		const gap = available / (n + 1);
		const halfFace = (faceSize - 1) / 2;

		for (let k = 0; k < n; k++) {
			const position = Math.round(gap * (k + 1) + k * faceSize + halfFace);
			this.cubes[k].render(position, EdgeMode.CLIP);
		}

		if (this.state === TimerState.SETUP) {
			this.progressBar.value = 1.0;
		} else if (this.state === TimerState.ALARM) {
			this.progressBar.value = 0.0;
		} else {
			this.progressBar.value = this.totalSeconds > 0 ? this.remainingSeconds / this.totalSeconds : 0.0;
		}
		this.progressBar.render();
	}

	handleInput(pad, command) {
		switch (command) {
			case Command.LEFT_PRESS:
				if (this.state === TimerState.SETUP || this.state === TimerState.PAUSED) {
					this._adjustMinutes(-1);
				}
				break;

			case Command.RIGHT_PRESS:
				if (this.state === TimerState.SETUP || this.state === TimerState.PAUSED) {
					this._adjustMinutes(1);
				}
				break;

			case Command.UP_PRESS:
				if (this.state === TimerState.SETUP || this.state === TimerState.PAUSED) {
					this._adjustMinutes(10);
				}
				break;

			case Command.DOWN_PRESS:
				if (this.state === TimerState.SETUP || this.state === TimerState.PAUSED) {
					this._adjustMinutes(-10);
				}
				break;

			case Command.FIRE_PRESS:
			case Command.FIRE2_PRESS:
				if (this.state === TimerState.SETUP) {
					if (this.totalMinutes > 0) {
						this._armFromTotalMinutes();
						this.state = TimerState.RUNNING;
					}
				} else if (this.state === TimerState.RUNNING) {
					this.state = TimerState.PAUSED;
				} else if (this.state === TimerState.PAUSED) {
					this.state = TimerState.RUNNING;
				}
				break;
		}
	}
}
