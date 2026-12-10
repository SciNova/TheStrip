import { Audio } from './audio/Audio.js';
import { Clock } from './Clock.js';

export const GameState = Object.freeze({
	COMPLETED: 'COMPLETED',
});

export class Game {
	constructor(name, system) {
		this.system = system;
		this.audio = system.audio;
		this.pixels = system.strip.pixels;
		this.resolution = system.strip.length;
		this.name = name;
		this.clock = new Clock();
		this.sounds = new Array(Audio.CHANNELS).fill(null);
		this.trackers = [];
		this.freeChannels = Audio.CHANNELS;
		this.audio.active = this;
	}

	init() {
		this.time = 0.0;
		this.levelTime = 0.0;
		this.level = 0;
		this.delayTime = 0.0;
	}

	loop() {
		const dt = this.clock.delta;
		this.time += dt;
		this.levelTime += dt;
		if (this.delayTime > 0.0) {
			this.delayTime -= dt;
			if (this.delayTime < 0.0) {
				this.delayTime = 0.0;
			}
		}
	}

	delay(seconds) {
		this.delayTime = seconds;
	}

	clear() {
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = 0;
		}
	}

	blend(index, value, alpha) {
		const a = this.pixels[index];
		const r = Math.round(((a >> 16) & 0xFF) + (((value >> 16) & 0xFF) - ((a >> 16) & 0xFF)) * alpha);
		const g = Math.round(((a >> 8) & 0xFF) + (((value >> 8) & 0xFF) - ((a >> 8) & 0xFF)) * alpha);
		const b = Math.round((a & 0xFF) + ((value & 0xFF) - (a & 0xFF)) * alpha);
		this.pixels[index] = (r << 16) | (g << 8) | b;
	}

	setLevel(n) {
		this.level = n;
	}

	nextLevel() {
		this.level += 1;
	}

	buildStage() {
	}

	playLevel() {
		this.buildStage();
		this.levelTime = 0.0;
		for (const tracker of this.trackers) {
			tracker.play();
		}
	}

	serialize() {
		return {
			time: this.time,
			levelTime: this.levelTime,
			level: this.level,
			state: this.state,
		};
	}

	deserialize(data) {
		this.time = data.time;
		this.levelTime = data.levelTime;
		this.level = data.level;
		this.state = data.state;
	}

	suspend() {
		this.system.suspend(this.id);
	}

	resume() {
		this.system.resume(this.id);
	}
}
