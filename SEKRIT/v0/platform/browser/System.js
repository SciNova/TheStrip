import { System as CoreSystem } from '../../core/System.js';
import { Clock } from '../../core/Clock.js';

export class System extends CoreSystem {
	constructor(resolution) {
		super(resolution);
		this.clock = new Clock();
	}

	loop() {
		super.loop();
		this.clock.updateTime(performance.now() / 1000);
		const now = new Date();
		this.time = now.getHours() * 3600 + now.getMinutes() * 60 + now.getSeconds() + now.getMilliseconds() / 1000;
		this.date = Math.floor(now.getTime() / 86400000);
	}
}
