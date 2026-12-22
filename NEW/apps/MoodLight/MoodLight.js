import { App } from '../App.js';
import { Command } from '../Command.js';

const SNAKE_CYCLE_DURATION = 0.5;
const THEME_FADE_DURATION = 1.5;
const RAMP_SPEED = 0.5;
const SPEED_STEP = 0.1;
const SPEED_MIN = 0.0;
const SPEED_MAX = 2.0;
const SPEED_RAMP_SPEED = 2.0;

const OCEAN_COLORS = [
	[0, 10, 60],
	[20, 70, 160],
	[110, 170, 230],
	[255, 255, 255],
];

const NATURE_COLORS = [
	[8, 45, 18],
	[30, 115, 55],
	[110, 125, 80],
	[196, 155, 110],
];

const FIRE_COLORS = [
	[60, 0, 0],
	[180, 30, 0],
	[255, 120, 0],
	[255, 200, 40],
];

function smoothstep(t) {
	return t * t * (3.0 - 2.0 * t);
}

function hsvToRgb(h, s, v) {
	h = h * 6.0;
	const i = Math.floor(h);
	const f = h - i;
	const p = v * (1.0 - s);
	const q = v * (1.0 - f * s);
	const t = v * (1.0 - (1.0 - f) * s);
	switch (((i % 6) + 6) % 6) {
		case 0: return [v, t, p];
		case 1: return [q, v, p];
		case 2: return [p, v, t];
		case 3: return [p, q, v];
		case 4: return [t, p, v];
		default: return [v, p, q];
	}
}

class PlasmaTheme {
	static SPEED = 1.8;
	static WARP = 0.35;

	scale = 0.0;
	colors = null;
	phase = 0.0;

	constructor(scale, colors) {
		this.scale = scale;
		this.colors = colors;
	}

	value(pos) {
		const twoPi = Math.PI * 2.0;
		const x = pos * this.scale * twoPi;
		const t = this.phase;
		const warp = PlasmaTheme.WARP * Math.sin(t * 0.31 + x * 0.5);
		let v = 0.0;
		v += Math.sin(x + warp + t);
		v += Math.sin(x * 1.7 - t * 0.8 + 2.1);
		v += Math.sin(x * 0.46 + t * 1.6 + 4.0);
		v += Math.sin((x + warp) * 2.3 - t * 1.1);
		return v * 0.25;
	}

	gradient(t) {
		const clamped = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
		const segments = this.colors.length - 1;
		const scaled = clamped * segments;
		let idx = Math.floor(scaled);
		if (idx > segments - 1)
			idx = segments - 1;
		const frac = scaled - idx;
		const a = this.colors[idx];
		const c = this.colors[idx + 1];
		return [
			a[0] + (c[0] - a[0]) * frac,
			a[1] + (c[1] - a[1]) * frac,
			a[2] + (c[2] - a[2]) * frac,
		];
	}

	update(deltaSeconds, gameSpeed) {
		this.phase += deltaSeconds * gameSpeed * PlasmaTheme.SPEED;
	}

	colorAt(pos) {
		const v = this.value(pos);
		return this.gradient((v + 1.0) * 0.5);
	}
}

const MoodLightMode = {
	WHITE: 0,
	COLOR: 1,
	OCEAN: 2,
	NATURE: 3,
	FIRE: 4,
};

export class MoodLight extends App {
	oceanTheme = new PlasmaTheme(1.2, OCEAN_COLORS);
	natureTheme = new PlasmaTheme(2.4, NATURE_COLORS);
	fireTheme = new PlasmaTheme(5.5, FIRE_COLORS);

	mode = MoodLightMode.WHITE;
	brightness = 0.5;
	temperature = 0.5;
	hue = 0.0;
	speed = 1.0;

	fading = false;
	fadeFromMode = MoodLightMode.WHITE;
	fadeProgress = 0.0;

	brightnessFade = false;
	brightnessFadeStartTime = 0;
	brightnessFadeStart = 0.0;
	brightnessFadeTarget = 0.0;

	brightnessRampDirection = 0;
	modeRampDirection = 0;

	themeFor(m) {
		switch (m) {
			case MoodLightMode.OCEAN: return this.oceanTheme;
			case MoodLightMode.NATURE: return this.natureTheme;
			case MoodLightMode.FIRE: return this.fireTheme;
			default: return null;
		}
	}

	modeColor(m, pos) {
		if (m === MoodLightMode.WHITE) {
			const coolR = 0.8, coolG = 0.8, coolB = 1.0;
			const warmR = 1.0, warmG = 0.6, warmB = 0.2;
			const t = this.temperature;
			return [
				(coolR + t * (warmR - coolR)) * 255.0,
				(coolG + t * (warmG - coolG)) * 255.0,
				(coolB + t * (warmB - coolB)) * 255.0,
			];
		}
		if (m === MoodLightMode.COLOR) {
			const [r, g, b] = hsvToRgb(this.hue, 1.0, 1.0);
			return [r * 255.0, g * 255.0, b * 255.0];
		}
		return this.themeFor(m).colorAt(pos);
	}

	switchMode() {
		this.fadeFromMode = this.mode;
		if (this.mode === MoodLightMode.FIRE) {
			this.mode = MoodLightMode.WHITE;
		} else {
			this.mode = this.mode + 1;
		}
		this.fadeProgress = 0.0;
		this.fading = true;
	}

	levelPressed() {
		const now = this.time;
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

	updateBrightnessFade() {
		if (!this.brightnessFade)
			return;
		const now = this.time;
		const elapsed = (now - this.brightnessFadeStartTime) >>> 0;
		const FADE_DURATION = 1000000;
		if (elapsed >= FADE_DURATION) {
			this.brightness = this.brightnessFadeTarget;
			this.brightnessFade = false;
		} else {
			const t = elapsed / FADE_DURATION;
			this.brightness = this.brightnessFadeStart + (this.brightnessFadeTarget - this.brightnessFadeStart) * t;
		}
	}

	updateRamps() {
		const dt = this.delta * 0.000001;

		if (this.brightnessRampDirection !== 0) {
			this.brightnessFade = false;
			this.brightness += this.brightnessRampDirection * RAMP_SPEED * dt;
			this.brightness = this.brightness < 0.0 ? 0.0 : (this.brightness > 1.0 ? 1.0 : this.brightness);
		}

		if (this.modeRampDirection !== 0) {
			if (this.mode === MoodLightMode.WHITE) {
				this.temperature += this.modeRampDirection * RAMP_SPEED * dt;
				this.temperature = this.temperature < 0.0 ? 0.0 : (this.temperature > 1.0 ? 1.0 : this.temperature);
			} else if (this.mode === MoodLightMode.COLOR) {
				this.hue += this.modeRampDirection * RAMP_SPEED * dt;
				this.hue = (((this.hue % 1.0) + 1.0) % 1.0);
			} else {
				this.speed += this.modeRampDirection * SPEED_RAMP_SPEED * dt;
				this.speed = this.speed < SPEED_MIN ? SPEED_MIN : (this.speed > SPEED_MAX ? SPEED_MAX : this.speed);
			}
		}
	}

	levelStep(direction) {
		this.brightnessFade = false;
		this.brightness += direction / 100.0;
		this.brightness = this.brightness < 0.0 ? 0.0 : (this.brightness > 1.0 ? 1.0 : this.brightness);
	}

	modeStep(direction) {
		if (this.mode === MoodLightMode.WHITE) {
			this.temperature += direction / 50.0;
			this.temperature = this.temperature < 0.0 ? 0.0 : (this.temperature > 1.0 ? 1.0 : this.temperature);
		} else if (this.mode === MoodLightMode.COLOR) {
			this.hue += direction / 360.0;
			this.hue = (((this.hue % 1.0) + 1.0) % 1.0);
		} else {
			this.speed += direction * SPEED_STEP;
			this.speed = this.speed < SPEED_MIN ? SPEED_MIN : (this.speed > SPEED_MAX ? SPEED_MAX : this.speed);
		}
	}

	loop() {
		this.updateBrightnessFade();
		this.updateRamps();

		if (this.brightness <= 0.0) {
			this.clear();
			return;
		}

		const deltaSeconds = this.delta * 0.000001;

		if (this.fading) {
			this.fadeProgress += deltaSeconds / THEME_FADE_DURATION;
			if (this.fadeProgress >= 1.0) {
				this.fading = false;
				this.fadeProgress = 1.0;
			}
			const fromTheme = this.themeFor(this.fadeFromMode);
			if (fromTheme !== null)
				fromTheme.update(deltaSeconds, this.speed);
		}

		const activeTheme = this.themeFor(this.mode);
		if (activeTheme !== null)
			activeTheme.update(deltaSeconds, this.speed);

		const mix = this.fading ? smoothstep(this.fadeProgress) : 1.0;

		for (let i = 0; i < this.resolution; i++) {
			const pos = i / this.resolution;
			let [r, g, b] = this.modeColor(this.mode, pos);

			if (this.fading) {
				const [fr, fg, fb] = this.modeColor(this.fadeFromMode, pos);
				r = fr + (r - fr) * mix;
				g = fg + (g - fg) * mix;
				b = fb + (b - fb) * mix;
			}

			r *= this.brightness;
			g *= this.brightness;
			b *= this.brightness;

			this.pixels[i] = (Math.round(r) << 16) | (Math.round(g) << 8) | Math.round(b);
		}
	}

	command(command) {
		switch (command) {
			case Command.FIRE_PRESS:
			case Command.A_PRESS:
			case Command.B_PRESS:
			case Command.C_PRESS:
			case Command.D_PRESS:
				this.levelPressed();
				break;

			case Command.FIRE2_PRESS:
				this.switchMode();
				break;

			case Command.DOWN_PRESS:
				this.brightnessRampDirection = -1;
				break;

			case Command.UP_PRESS:
				this.brightnessRampDirection = 1;
				break;

			case Command.DOWN_RELEASE:
				if (this.brightnessRampDirection === -1)
					this.brightnessRampDirection = 0;
				break;

			case Command.UP_RELEASE:
				if (this.brightnessRampDirection === 1)
					this.brightnessRampDirection = 0;
				break;

			case Command.LEFT_PRESS:
				this.modeRampDirection = -1;
				break;

			case Command.RIGHT_PRESS:
				this.modeRampDirection = 1;
				break;

			case Command.LEFT_RELEASE:
				if (this.modeRampDirection === -1)
					this.modeRampDirection = 0;
				break;

			case Command.RIGHT_RELEASE:
				if (this.modeRampDirection === 1)
					this.modeRampDirection = 0;
				break;

			case Command.ENCODER_LEFT:
				this.levelStep(-1);
				break;

			case Command.ENCODER_RIGHT:
				this.levelStep(1);
				break;

			case Command.ENCODER2_LEFT:
				this.modeStep(-1);
				break;

			case Command.ENCODER2_RIGHT:
				this.modeStep(1);
				break;
		}
	}
}
