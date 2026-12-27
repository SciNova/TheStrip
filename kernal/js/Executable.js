import { RESOLUTION } from './config.js';
import { kernal, Kernal } from './kernal.js';
import { phonMaster } from './PhonMaster.js';
import { Bleep } from '../../programs/Bleep.js';

export class Executable {
	create = null;
	destroy = null;

	time = 0;
	delta = 0;
	delayTime = 0;
	pixels = new Array(RESOLUTION).fill(0);
	resolution = RESOLUTION;

	loop() {
	}

	command(command) {
	}

	clear() {
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = 0;
		}
	}

	play(sound, blop) {
		if (typeof sound === 'number') {
			if (kernal.bleeps)
				this.play(kernal.bleeps[sound], kernal.blops ? kernal.blops[sound] : null);
		} else if (sound instanceof Bleep) {
			if (kernal.theme === Kernal.Theme.MODERN && blop)
				this.play(blop);
			else
				phonMaster.playBleep(sound, this.time);
		} else if (kernal.theme === Kernal.Theme.MODERN && sound) {
			phonMaster.playBlop(sound, this.time);
		}
	}

	seed(x) {
		SEED(x);
	}

	rnd() {
		return RANDOM();
	}

	hsvToRgb(h, s, v) {
		h = h * 6.0;
		const i = Math.floor(h);
		const f = h - i;
		const p = v * (1.0 - s);
		const q = v * (1.0 - f * s);
		const t = v * (1.0 - (1.0 - f) * s);
		let r, g, b;
		switch (((i % 6) + 6) % 6) {
			case 0: r = v; g = t; b = p; break;
			case 1: r = q; g = v; b = p; break;
			case 2: r = p; g = v; b = t; break;
			case 3: r = p; g = q; b = v; break;
			case 4: r = t; g = p; b = v; break;
			default: r = v; g = p; b = q; break;
		}
		return (Math.floor(r * 255) << 16) | (Math.floor(g * 255) << 8) | Math.floor(b * 255);
	}

	abs(x) {
		return Math.abs(x);
	}

	floor(x) {
		return Math.floor(x);
	}

	ceil(x) {
		return Math.ceil(x);
	}

	trunc(x) {
		return Math.trunc(x);
	}

	round(x) {
		return Math.round(x);
	}

	mod(x, y) {
		return x % y;
	}

	min(x, y) {
		return Math.min(x, y);
	}

	max(x, y) {
		return Math.max(x, y);
	}

	hypot(x, y) {
		return Math.hypot(x, y);
	}

	sin(x) {
		return Math.sin(x);
	}

	cos(x) {
		return Math.cos(x);
	}

	tan(x) {
		return Math.tan(x);
	}

	asin(x) {
		return Math.asin(x);
	}

	acos(x) {
		return Math.acos(x);
	}

	atan(x) {
		return Math.atan(x);
	}

	atan2(y, x) {
		return Math.atan2(y, x);
	}

	sinh(x) {
		return Math.sinh(x);
	}

	cosh(x) {
		return Math.cosh(x);
	}

	tanh(x) {
		return Math.tanh(x);
	}

	asinh(x) {
		return Math.asinh(x);
	}

	acosh(x) {
		return Math.acosh(x);
	}

	atanh(x) {
		return Math.atanh(x);
	}

	exp(x) {
		return Math.exp(x);
	}

	log(x) {
		return Math.log(x);
	}

	log2(x) {
		return Math.log2(x);
	}

	log10(x) {
		return Math.log10(x);
	}

	pow(x, y) {
		return Math.pow(x, y);
	}

	sqrt(x) {
		return Math.sqrt(x);
	}

	cbrt(x) {
		return Math.cbrt(x);
	}
}
