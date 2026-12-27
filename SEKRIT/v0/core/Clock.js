export class Clock {
	constructor() {
		this.time = 0.0;
		this.delta = 0.0;
	}

	updateTime(time) {
		this.delta = this.time === 0.0 ? 0.0 : time - this.time;
		this.time = time;
	}

	update(delta) {
		this.delta = delta;
		this.time += delta;
	}
}
