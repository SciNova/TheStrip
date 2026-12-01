export class Clock {
	constructor() {
		this.rtc = 0.0;
		this.time = 0.0;
		this.delta = 0.0;
		this.now = null;
	}

	update() {
		const now = this.now();
		this.delta = this.time === 0.0 ? 0.0 : now - this.time;
		this.time = now;
		this.rtc += this.delta;
	}
}
