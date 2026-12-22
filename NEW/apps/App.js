const RESOLUTION = 120;

export class App {
	time = 0;
	delta = 0;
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

	seed(x) {
	}

	rnd() {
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
