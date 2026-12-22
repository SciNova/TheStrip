import { kernal } from './kernal.js';

const PLASMA_SPEED = 1.8;
const PLASMA_WARP = 0.35;
const PLASMA_SCALE = 1.2;
const PLASMA_COLORS = [[0, 10, 60], [20, 70, 160], [110, 170, 230], [255, 255, 255]];

function plasmaValue(x, t) {
	const warp = PLASMA_WARP * Math.sin(t * 0.31 + x * 0.5);
	let v = 0;
	v += Math.sin(x + warp + t);
	v += Math.sin(x * 1.7 - t * 0.8 + 2.1);
	v += Math.sin(x * 0.46 + t * 1.6 + 4.0);
	v += Math.sin((x + warp) * 2.3 - t * 1.1);
	return v * 0.25;
}

function plasmaGradient(t) {
	const clamped = Math.max(0, Math.min(1, t));
	const segments = PLASMA_COLORS.length - 1;
	const scaled = clamped * segments;
	const idx = Math.min(segments - 1, Math.floor(scaled));
	const frac = scaled - idx;
	const a = PLASMA_COLORS[idx];
	const b = PLASMA_COLORS[idx + 1];
	return [
		a[0] + (b[0] - a[0]) * frac,
		a[1] + (b[1] - a[1]) * frac,
		a[2] + (b[2] - a[2]) * frac,
	];
}

export class Application {
	time = 0;
	delta = 0;
	delayTime = 0;
	phase = 0.0;

	init() {
		this.time = 0;
		this.delta = 0;
		this.delayTime = 0;
		this.phase = 0.0;
	}

	loop() {
		this.phase += this.delta * 0.000001 * PLASMA_SPEED;
		const twoPi = Math.PI * 2;
		for (let i = 0; i < kernal.resolution; i++) {
			const x = (i / kernal.resolution) * PLASMA_SCALE * twoPi;
			const v = plasmaValue(x, this.phase);
			const [r, g, b] = plasmaGradient((v + 1) * 0.5);
			const pixel = kernal.pixels[i];
			pixel.r = Math.round(r);
			pixel.g = Math.round(g);
			pixel.b = Math.round(b);
		}
	}
}

export const application = new Application();
