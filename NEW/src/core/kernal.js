import { application } from './application.js';
import { Command } from './command.js';
import { FPS, SAMPLERATE } from './common.js';

export class Pixel {
	dummy = 0;
	r = 0;
	g = 0;
	b = 0;
}

export class SystemState {
	static OFF = 0;
	static MENU = 1;
	static APP = 2;
}

export class Kernal {
	static RESOLUTION = 120;
	static SAMPLERATE_INTERVAL = 1000000 / SAMPLERATE;
	static FPS_INTERVAL = 1000000 / FPS;

	#tck = 0;
	#refresh = 0;

	time = 0;
	delta = 0;
	uptime = {
		seconds: 0,
		microseconds: 0,
	};
	state = SystemState.OFF;
	paused = false;
	pixels = Array.from({ length: Kernal.RESOLUTION }, () => new Pixel());
	resolution = Kernal.RESOLUTION;

	init() {
		this.#tck = GETTIME();
		this.time = this.#tck;
		this.#refresh = this.#tck;
		this.uptime.seconds = 0;
		this.uptime.microseconds = 0;
		application.init();
		this.state = SystemState.APP;
		this.paused = false;
	}

	loop() {
		const now = GETTIME();
		const delta = (now - this.#tck) >>> 0;
		this.#tck = now;
		if (this.state !== SystemState.OFF) {
			this.uptime.microseconds += delta;
			if (this.uptime.microseconds >= 1000000) {
				this.uptime.microseconds -= 1000000;
				this.uptime.seconds++;
			}
		}
		if ((this.#tck - this.#refresh) >>> 0 >= Kernal.FPS_INTERVAL) {
			this.#refresh = this.#tck;
			// renderPixels()
		}
		if (this.state === SystemState.APP && !this.paused) {
			application.delta = delta;
			application.time = (application.time + delta) >>> 0;
			if (application.delayTime > 0) {
				if (delta >= application.delayTime) {
					application.delayTime = 0;
				} else {
					application.delayTime -= delta;
				}
			}
			application.loop();
		}
		for (;;) {
			const microseconds = this.time % 1000000;
			let samplerateStep = Math.floor(microseconds / Kernal.SAMPLERATE_INTERVAL);
			while (Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL) <= microseconds)
				samplerateStep++;
			const samplerateTime = Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL);
			const gap = samplerateTime - microseconds;
			if (gap > ((this.#tck - this.time) >>> 0))
				return;
			this.delta = gap;
			this.time = (this.time + gap) >>> 0;
			// renderAudio()
		}
	}

	command(command) {
		switch (command) {
			case Command.POWER_RELEASE:
				if (this.state === SystemState.OFF) {
					this.state = SystemState.APP;
				} else if (this.state === SystemState.APP) {
					this.state = SystemState.OFF;
				}
				break;
			case Command.POWER_HOLD:
				this.init();
				break;
			case Command.PAUSE_PRESS:
				if (this.state === SystemState.APP) {
					this.paused = !this.paused;
				}
				break;
			case Command.MENU_HOLD:
				if (this.state === SystemState.APP) {
					application.init();
				}
				break;
		}
	}
}

export const kernal = new Kernal();
