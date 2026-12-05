import { Game, GameId } from '../../core/Game.js';
import { Command } from '../../core/Command.js';
import { System } from '../../core/System.js';

const FADE_DURATION = 1.0;
const RAMP_SPEED = 0.5;

export class ColorLight extends Game {
	constructor(system) {
		super('ColorLight', system);
		this.id = GameId.COLOR_LIGHT;
		this.init();
	}

	init() {
		super.init();
		this.mode = 0;
		this.brightness = 0.5;
		this.temperature = 0.5;
		this.hue = 0.0;
		this.fading = false;
		this.fadeStartTime = 0.0;
		this.fadeStartBrightness = 0.0;
		this.fadeTargetBrightness = 0.0;
		this.brightnessRampDirection = 0;
		this.modeRampDirection = 0;
	}

	serialize() {
		return {
			mode: this.mode,
			brightness: this.brightness,
			temperature: this.temperature,
			hue: this.hue,
			fading: this.fading,
			fadeStartTime: this.fadeStartTime,
			fadeStartBrightness: this.fadeStartBrightness,
			fadeTargetBrightness: this.fadeTargetBrightness,
			brightnessRampDirection: this.brightnessRampDirection,
			modeRampDirection: this.modeRampDirection,
		};
	}

	_levelStep(direction) {
		this.fading = false;
		this.brightness += direction / 100.0;
		this.brightness = Math.max(0.0, Math.min(1.0, this.brightness));
	}

	_modeStep(direction) {
		if (this.mode === 0) {
			this.temperature += direction / 50.0;
			this.temperature = Math.max(0.0, Math.min(1.0, this.temperature));
		} else {
			this.hue += direction / 360.0;
			this.hue = ((this.hue % 1.0) + 1.0) % 1.0;
		}
	}

	_levelPressed() {
		const now = this.clock.time;
		if (this.fading) {
			this.fadeStartBrightness = this.brightness;
			this.fadeTargetBrightness = this.fadeTargetBrightness === 1.0 ? 0.0 : 1.0;
			this.fadeStartTime = now;
		} else {
			this.fading = true;
			this.fadeStartTime = now;
			this.fadeStartBrightness = this.brightness;
			this.fadeTargetBrightness = this.brightness < 1.0 ? 1.0 : 0.0;
		}
	}

	_modePressed() {
		this.mode = this.mode === 0 ? 1 : 0;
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

	_updateRamps() {
		const dt = this.clock.delta;

		if (this.brightnessRampDirection !== 0) {
			this.fading = false;
			this.brightness += this.brightnessRampDirection * RAMP_SPEED * dt;
			this.brightness = Math.max(0.0, Math.min(1.0, this.brightness));
		}

		if (this.modeRampDirection !== 0) {
			if (this.mode === 0) {
				this.temperature += this.modeRampDirection * RAMP_SPEED * dt;
				this.temperature = Math.max(0.0, Math.min(1.0, this.temperature));
			} else {
				this.hue += this.modeRampDirection * RAMP_SPEED * dt;
				this.hue = ((this.hue % 1.0) + 1.0) % 1.0;
			}
		}
	}

	loop() {
		super.loop();
		this._updateFade();
		this._updateRamps();
		if (this.brightness <= 0.0) {
			this.clear();
			return;
		}
		let color;
		if (this.mode === 0) {
			const coolR = 0.8, coolG = 0.8, coolB = 1.0;
			const warmR = 1.0, warmG = 0.6, warmB = 0.2;
			const t = this.temperature;
			const r = (coolR + t * (warmR - coolR)) * this.brightness;
			const g = (coolG + t * (warmG - coolG)) * this.brightness;
			const b = (coolB + t * (warmB - coolB)) * this.brightness;
			const r8 = Math.floor(r * 255);
			const g8 = Math.floor(g * 255);
			const b8 = Math.floor(b * 255);
			color = (r8 << 16) | (g8 << 8) | b8;
		} else {
			color = System.hsvToRgb(this.hue, 1, this.brightness);
		}
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = color;
		}
	}

	handleInput(pad, command) {
		switch (command) {
			case Command.FIRE_PRESS:
			case Command.A_PRESS:
			case Command.B_PRESS:
			case Command.C_PRESS:
			case Command.D_PRESS:
				this._levelPressed();
				break;

			case Command.FIRE2_PRESS:
				this._modePressed();
				break;

			case Command.DOWN_PRESS:
				this.brightnessRampDirection = -1;
				break;

			case Command.UP_PRESS:
				this.brightnessRampDirection = 1;
				break;

			case Command.DOWN_RELEASE:
				if (this.brightnessRampDirection === -1) {
					this.brightnessRampDirection = 0;
				}
				break;

			case Command.UP_RELEASE:
				if (this.brightnessRampDirection === 1) {
					this.brightnessRampDirection = 0;
				}
				break;

			case Command.LEFT_PRESS:
				this.modeRampDirection = -1;
				break;

			case Command.RIGHT_PRESS:
				this.modeRampDirection = 1;
				break;

			case Command.LEFT_RELEASE:
				if (this.modeRampDirection === -1) {
					this.modeRampDirection = 0;
				}
				break;

			case Command.RIGHT_RELEASE:
				if (this.modeRampDirection === 1) {
					this.modeRampDirection = 0;
				}
				break;

			case Command.ENCODER_LEFT:
				this._levelStep(-1);
				break;

			case Command.ENCODER_RIGHT:
				this._levelStep(1);
				break;

			case Command.ENCODER2_LEFT:
				this._modeStep(-1);
				break;

			case Command.ENCODER2_RIGHT:
				this._modeStep(1);
				break;
		}
	}
}
