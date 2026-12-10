import { Game } from '../../core/Game.js';
import { Library } from '../../core/Library.js';
import { Command } from '../../core/Command.js';
import { System } from '../../core/System.js';

const FADE_DURATION = 1.0;
const THEME_FADE_DURATION = 1.5;
const RAMP_SPEED = 0.5;
const SPEED_STEP = 0.1;
const SPEED_MIN = 0.0;
const SPEED_MAX = 2.0;
const SPEED_RAMP_SPEED = 2.0;

const Mode = Object.freeze({
	WHITE: 0,
	COLOR: 1,
	OCEAN: 2,
	NATURE: 3,
	FIRE: 4,
});

function smoothstep(t) {
	return t * t * (3 - 2 * t);
}

class PlasmaTheme {
	static SPEED = 1.8;
	static WARP = 0.35;

	constructor(game, scale, colors) {
		this.game = game;
		this.scale = scale;
		this.colors = colors;
		this.phase = 0.0;
	}

	update() {
		this.phase += this.game.clock.delta * this.game.speed * PlasmaTheme.SPEED;
	}

	colorAt(pos) {
		const v = this._value(pos);
		const [r, g, b] = this._gradient((v + 1) * 0.5);
		return (Math.round(r) << 16) | (Math.round(g) << 8) | Math.round(b);
	}

	_value(pos) {
		const twoPi = Math.PI * 2;
		const x = pos * this.scale * twoPi;
		const t = this.phase;
		const warp = PlasmaTheme.WARP * Math.sin(t * 0.31 + x * 0.5);
		let v = 0;
		v += Math.sin(x + warp + t);
		v += Math.sin(x * 1.7 - t * 0.8 + 2.1);
		v += Math.sin(x * 0.46 + t * 1.6 + 4.0);
		v += Math.sin((x + warp) * 2.3 - t * 1.1);
		return v * 0.25;
	}

	_gradient(t) {
		const clamped = Math.max(0, Math.min(1, t));
		const segments = this.colors.length - 1;
		const scaled = clamped * segments;
		const idx = Math.min(segments - 1, Math.floor(scaled));
		const frac = scaled - idx;
		const a = this.colors[idx];
		const b = this.colors[idx + 1];
		return [
			a[0] + (b[0] - a[0]) * frac,
			a[1] + (b[1] - a[1]) * frac,
			a[2] + (b[2] - a[2]) * frac,
		];
	}
}

export class MoodLight extends Game {
	constructor(system) {
		super('MoodLight', system);
		this.id = Library.AppID.MOOD_LIGHT;
		this.init();
	}

	init() {
		super.init();

		this.themes = [
			new PlasmaTheme(this, 1.2, [[0, 10, 60], [20, 70, 160], [110, 170, 230], [255, 255, 255]]),
			new PlasmaTheme(this, 2.4, [[8, 45, 18], [30, 115, 55], [110, 125, 80], [196, 155, 110]]),
			new PlasmaTheme(this, 5.5, [[60, 0, 0], [180, 30, 0], [255, 120, 0], [255, 200, 40]]),
		];

		this.mode = Mode.WHITE;
		this.brightness = 0.5;
		this.temperature = 0.5;
		this.hue = 0.0;
		this.speed = 1.0;

		this.fading = false;
		this.fadeFromMode = Mode.WHITE;
		this.fadeProgress = 0.0;

		this.brightnessFade = false;
		this.brightnessFadeStartTime = 0.0;
		this.brightnessFadeStart = 0.0;
		this.brightnessFadeTarget = 0.0;

		this.brightnessRampDirection = 0;
		this.modeRampDirection = 0;
	}

	serialize() {
		return {
			mode: this.mode,
			brightness: this.brightness,
			temperature: this.temperature,
			hue: this.hue,
			speed: this.speed,
		};
	}

	_modeColor(mode, pos) {
		if (mode === Mode.WHITE) {
			const coolR = 0.8, coolG = 0.8, coolB = 1.0;
			const warmR = 1.0, warmG = 0.6, warmB = 0.2;
			const t = this.temperature;
			const r = Math.round((coolR + t * (warmR - coolR)) * 255);
			const g = Math.round((coolG + t * (warmG - coolG)) * 255);
			const b = Math.round((coolB + t * (warmB - coolB)) * 255);
			return (r << 16) | (g << 8) | b;
		}
		if (mode === Mode.COLOR) {
			return System.hsvToRgb(this.hue, 1, 1);
		}
		return this.themes[mode - Mode.OCEAN].colorAt(pos);
	}

	_switchMode() {
		this.fadeFromMode = this.mode;
		if (this.mode === Mode.FIRE) {
			this.mode = Mode.WHITE;
		} else {
			this.mode += 1;
		}
		this.fadeProgress = 0.0;
		this.fading = true;
	}

	_levelPressed() {
		const now = this.clock.time;
		if (this.brightnessFade) {
			this.brightnessFadeStart = this.brightness;
			this.brightnessFadeTarget = this.brightnessFadeTarget === 1.0 ? 0.0 : 1.0;
			this.brightnessFadeStartTime = now;
		} else {
			this.brightnessFade = true;
			this.brightnessFadeStartTime = now;
			this.brightnessFadeStart = this.brightness;
			this.brightnessFadeTarget = this.brightness < 1.0 ? 1.0 : 0.0;
		}
	}

	_updateBrightnessFade() {
		if (!this.brightnessFade) {
			return;
		}
		const now = this.clock.time;
		const elapsed = now - this.brightnessFadeStartTime;
		if (elapsed >= FADE_DURATION) {
			this.brightness = this.brightnessFadeTarget;
			this.brightnessFade = false;
		} else {
			const t = elapsed / FADE_DURATION;
			this.brightness = this.brightnessFadeStart + (this.brightnessFadeTarget - this.brightnessFadeStart) * t;
		}
	}

	_updateRamps() {
		const dt = this.clock.delta;

		if (this.brightnessRampDirection !== 0) {
			this.brightnessFade = false;
			this.brightness += this.brightnessRampDirection * RAMP_SPEED * dt;
			this.brightness = Math.max(0.0, Math.min(1.0, this.brightness));
		}

		if (this.modeRampDirection !== 0) {
			if (this.mode === Mode.WHITE) {
				this.temperature += this.modeRampDirection * RAMP_SPEED * dt;
				this.temperature = Math.max(0.0, Math.min(1.0, this.temperature));
			} else if (this.mode === Mode.COLOR) {
				this.hue += this.modeRampDirection * RAMP_SPEED * dt;
				this.hue = ((this.hue % 1.0) + 1.0) % 1.0;
			} else {
				this.speed += this.modeRampDirection * SPEED_RAMP_SPEED * dt;
				this.speed = Math.max(SPEED_MIN, Math.min(SPEED_MAX, this.speed));
			}
		}
	}

	_levelStep(direction) {
		this.brightnessFade = false;
		this.brightness += direction / 100.0;
		this.brightness = Math.max(0.0, Math.min(1.0, this.brightness));
	}

	_modeStep(direction) {
		if (this.mode === Mode.WHITE) {
			this.temperature += direction / 50.0;
			this.temperature = Math.max(0.0, Math.min(1.0, this.temperature));
		} else if (this.mode === Mode.COLOR) {
			this.hue += direction / 360.0;
			this.hue = ((this.hue % 1.0) + 1.0) % 1.0;
		} else {
			this.speed += direction * SPEED_STEP;
			this.speed = Math.max(SPEED_MIN, Math.min(SPEED_MAX, this.speed));
		}
	}

	loop() {
		super.loop();

		this._updateBrightnessFade();
		this._updateRamps();

		if (this.brightness <= 0.0) {
			this.clear();
			return;
		}

		if (this.fading) {
			this.fadeProgress += this.clock.delta / THEME_FADE_DURATION;
			if (this.fadeProgress >= 1.0) {
				this.fading = false;
				this.fadeProgress = 1.0;
			}
			if (this.fadeFromMode >= Mode.OCEAN) {
				this.themes[this.fadeFromMode - Mode.OCEAN].update();
			}
		}

		if (this.mode >= Mode.OCEAN) {
			this.themes[this.mode - Mode.OCEAN].update();
		}

		const mix = this.fading ? smoothstep(this.fadeProgress) : 1.0;

		for (let i = 0; i < this.resolution; i++) {
			const pos = i / this.resolution;
			const colorTo = this._modeColor(this.mode, pos);
			let r = (colorTo >> 16) & 0xFF;
			let g = (colorTo >> 8) & 0xFF;
			let b = colorTo & 0xFF;

			if (this.fading) {
				const colorFrom = this._modeColor(this.fadeFromMode, pos);
				const fr = (colorFrom >> 16) & 0xFF;
				const fg = (colorFrom >> 8) & 0xFF;
				const fb = colorFrom & 0xFF;
				r = fr + (r - fr) * mix;
				g = fg + (g - fg) * mix;
				b = fb + (b - fb) * mix;
			}

			r = Math.round(r * this.brightness);
			g = Math.round(g * this.brightness);
			b = Math.round(b * this.brightness);
			this.pixels[i] = (r << 16) | (g << 8) | b;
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
				this._switchMode();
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