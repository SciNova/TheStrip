import { Command } from '../../programs/Command.js';
import { FPS, SAMPLERATE, RESOLUTION } from './config.js';
import { phonMaster } from './PhonMaster.js';

export class Kernal {
	static State = class {
		static OFF = 0;
		static LAUNCHER = 1;
		static PROGRAM = 2;
	};

	static Theme = class {
		static RETRO = 0;
		static MODERN = 1;
	};

	static RESOLUTION = RESOLUTION;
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
	state = Kernal.State.OFF;
	paused = false;
	pixels = new Array(RESOLUTION).fill(0);
	resolution = RESOLUTION;
	program = null;
	theme = Kernal.Theme.MODERN;
	bleeps = null;
	blops = null;

	init() {
		this.#tck = GETTIME();
		this.time = this.#tck;
		this.#refresh = this.#tck;
		this.uptime.seconds = 0;
		this.uptime.microseconds = 0;
		if (this.program) {
			if (this.program.destroy)
				this.program.destroy();
			this.program.time = 0;
			this.program.delta = 0;
			this.program.delayTime = 0;
			phonMaster.clear();
			if (this.program.create)
				this.program.create();
		}
		this.state = Kernal.State.PROGRAM;
		this.paused = false;
	}

	loop() {
		const now = GETTIME();
		const delta = (now - this.#tck) >>> 0;
		this.#tck = now;
		if (this.state !== Kernal.State.OFF) {
			this.uptime.microseconds += delta;
			if (this.uptime.microseconds >= 1000000) {
				this.uptime.microseconds -= 1000000;
				this.uptime.seconds++;
			}
		}
		if ((this.#tck - this.#refresh) >>> 0 >= Kernal.FPS_INTERVAL) {
			this.#refresh = this.#tck;
			RENDER();
		}
		const running = this.state === Kernal.State.PROGRAM && !this.paused && this.program;
		const before = running ? this.program.time : 0;
		for (;;) {
			const microseconds = this.time % 1000000;
			let samplerateStep = Math.floor(microseconds / Kernal.SAMPLERATE_INTERVAL);
			while (Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL) <= microseconds)
				samplerateStep++;
			const samplerateTime = Math.round(samplerateStep * Kernal.SAMPLERATE_INTERVAL);
			const gap = samplerateTime - microseconds;
			if (gap > ((this.#tck - this.time) >>> 0))
				break;
			this.delta = gap;
			this.time = (this.time + gap) >>> 0;
			if (running) {
				this.program.time = (this.program.time + gap) >>> 0;
				phonMaster.render(this.program.time);
			} else {
				phonMaster.silence();
			}
		}
		if (running) {
			this.program.delta = (this.program.time - before) >>> 0;
			if (this.program.delayTime > 0) {
				if (this.program.delta >= this.program.delayTime) {
					this.program.delayTime = 0;
				} else {
					this.program.delayTime -= this.program.delta;
				}
			}
			this.program.loop();
		}
	}

	command(command) {
		switch (command) {
			case Command.POWER_SHORT_PRESS:
				if (this.state === Kernal.State.OFF) {
					this.state = Kernal.State.PROGRAM;
				} else if (this.state === Kernal.State.PROGRAM) {
					this.state = Kernal.State.OFF;
				}
				break;
			case Command.POWER_LONG_PRESS:
				this.init();
				break;
			case Command.PLAY_PAUSE_PRESS:
				if (this.state === Kernal.State.PROGRAM) {
					this.paused = !this.paused;
				}
				break;
			case Command.MENU_LONG_PRESS:
				if (this.state === Kernal.State.PROGRAM && this.program) {
					if (this.program.destroy)
						this.program.destroy();
					this.program.time = 0;
					this.program.delayTime = 0;
					phonMaster.clear();
					if (this.program.create)
						this.program.create();
				}
				break;
			case Command.A_PRESS: case Command.A_RELEASE:
			case Command.B_PRESS: case Command.B_RELEASE:
			case Command.C_PRESS: case Command.C_RELEASE:
			case Command.D_PRESS: case Command.D_RELEASE:
			case Command.X_PRESS: case Command.X_RELEASE:
			case Command.Y_PRESS: case Command.Y_RELEASE:
			case Command.Z_PRESS: case Command.Z_RELEASE:
			case Command.W_PRESS: case Command.W_RELEASE:
			case Command.FIRE_PRESS: case Command.FIRE_RELEASE:
			case Command.FIRE2_PRESS: case Command.FIRE2_RELEASE:
			case Command.UP_PRESS: case Command.UP_RELEASE:
			case Command.DOWN_PRESS: case Command.DOWN_RELEASE:
			case Command.LEFT_PRESS: case Command.LEFT_RELEASE:
			case Command.RIGHT_PRESS: case Command.RIGHT_RELEASE:
			case Command.PREV_SHORT_PRESS: case Command.PREV_LONG_PRESS:
			case Command.NEXT_SHORT_PRESS: case Command.NEXT_LONG_PRESS:
				if (this.state === Kernal.State.PROGRAM && this.program) {
					this.program.command(command);
				}
				break;
		}
	}
}

export const kernal = new Kernal();
