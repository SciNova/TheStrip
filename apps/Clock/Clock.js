import { Game, GameId } from '../../core/Game.js';
import { Color } from '../../core/Color.js';
import { Command } from '../../core/Command.js';
import { SystemSound } from '../../core/audio/SystemSound.js';
import { Square } from '../../core/graphics/Square.js';
import { EdgeMode } from '../../core/graphics/EdgeMode.js';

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

const FADE_DURATION = 1.0;

export class Clock extends Game {
	static DIGIT_FACE_SIZE = 21;
	static DIGIT_COUNT = 4;

	constructor(system) {
		super('Clock', system);
		this.id = GameId.CLOCK;
		this.cubes = [];
		for (let i = 0; i < Clock.DIGIT_COUNT; i++) {
			this.cubes.push(new Square(this, DIGIT_PATTERNS));
		}
		this.lastSecond = -1;
		this.showColon = true;
		this.muted = false;
		this.brightness = 1.0;
		this.fading = false;
		this.fadeStartTime = 0.0;
		this.fadeStartBrightness = 0.0;
		this.fadeTargetBrightness = 0.0;
		this.init();
		this.updateDisplay();
	}

	init() {
		super.init();
	}

	_levelPressed() {
		const now = this.clock.time;
		if (this.fading) {
			this.fadeStartBrightness = this.brightness;
			this.fadeTargetBrightness = this.fadeTargetBrightness === 1.0 ? 0.25 : 1.0;
			this.fadeStartTime = now;
		} else {
			this.fading = true;
			this.fadeStartTime = now;
			this.fadeStartBrightness = this.brightness;
			this.fadeTargetBrightness = this.brightness < 1.0 ? 1.0 : 0.25;
		}
	}

	_updateFade() {
		if (!this.fading) {
			return;
		}
		const now = this.clock.time;
		const elapsed = now - this.fadeStartTime;
		if (elapsed >= FADE_DURATION) {
			this.brightness = this.fadeTargetBrightness;
			this.fading = false;
		} else {
			const t = elapsed / FADE_DURATION;
			this.brightness = this.fadeStartBrightness + (this.fadeTargetBrightness - this.fadeStartBrightness) * t;
		}
	}

	setDigit(cubeIdx, digit) {
		this.cubes[cubeIdx].rotation = digit / 10.0;
		this.cubes[cubeIdx].update();
	}

	updateDisplay() {
		const totalSeconds = Math.floor(this.system.time);
		const minutes = Math.floor(totalSeconds / 60) % 100;
		const seconds = totalSeconds % 60;
		this.setDigit(0, Math.floor(minutes / 10));
		this.setDigit(1, minutes % 10);
		this.setDigit(2, Math.floor(seconds / 10));
		this.setDigit(3, seconds % 10);
	}

	loop() {
		super.loop();
		this._updateFade();

		const currentSecond = Math.floor(this.system.time);
		if (currentSecond !== this.lastSecond) {
			this.lastSecond = currentSecond;
			this.showColon = !this.showColon;
			this.updateDisplay();
			if (!this.muted) {
				this.audio.play(SystemSound.TICK);
			}
		}

		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = Color.DARK_BLUE;
		}

		const faceSize = Clock.DIGIT_FACE_SIZE;
		const n = Clock.DIGIT_COUNT;
		const available = Math.max(0, this.resolution - n * faceSize);
		const gap = available / (n + 1);
		const halfFace = (faceSize - 1) / 2;

		const positions = [];
		for (let k = 0; k < n; k++) {
			positions.push(Math.round(gap * (k + 1) + k * faceSize + halfFace));
		}
		for (let k = 0; k < n; k++) {
			this.cubes[k].render(positions[k], EdgeMode.CLIP);
		}

		if (this.showColon) {
			const gapStart = positions[1] + halfFace + 1;
			const gapEnd = positions[2] - halfFace - 1;
			const colonX = gapStart + Math.floor((gapEnd - gapStart - 1) / 2);
			if (colonX >= 0 && colonX < this.resolution) {
				this.pixels[colonX] = Color.WHITE;
			}
			if (colonX + 1 < this.resolution) {
				this.pixels[colonX + 1] = Color.WHITE;
			}
		}

		for (let i = 0; i < this.resolution; i++) {
			const packed = this.pixels[i];
			const r = Math.floor(((packed >> 16) & 0xFF) * this.brightness);
			const g = Math.floor(((packed >> 8) & 0xFF) * this.brightness);
			const b = Math.floor((packed & 0xFF) * this.brightness);
			this.pixels[i] = (r << 16) | (g << 8) | b;
		}
	}

	handleInput(pad, command) {
		if (command === Command.A_PRESS || command === Command.LEFT_PRESS || command === Command.UP_PRESS || command === Command.FIRE_PRESS) {
			this.muted = !this.muted;
		} else if (command === Command.B_PRESS || command === Command.C_PRESS || command === Command.D_PRESS || command === Command.RIGHT_PRESS || command === Command.DOWN_PRESS || command === Command.FIRE2_PRESS) {
			this._levelPressed();
		}
	}
}
