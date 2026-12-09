import { Audio } from './audio/Audio.js';
import { Clock } from './Clock.js';

export const GameId = Object.freeze({
	COLOR_LIGHT: 1,
	MOODLIGHT: 2,
	DICES: 3,
	TIMER: 4,
	SIGN: 5,
	SIGNALER: 6,
	CLOCK: 7,
	DEMO_SCENE: 8,
	DARTS: 9,
	DINO: 10,
	FLAPPY_BIRD: 11,
	PACMAN: 12,
	RACE: 13,
	SIMON: 14,
	SIMON3: 15,
	SLOTS: 16,
	STACK: 17,
	STACK4: 18,

	DRAFT_BOMBERMAN: 19,
	DRAFT_BREAKOUT: 20,
	DRAFT_GOLF: 21,
	DRAFT_MEMORY_MATCH: 22,
	DRAFT_SHOOTERS: 23,
	DRAFT_TEST: 24,
	DRAFT_ASTEROIDS_Z: 25,
	DRAFT_BLACKJACK: 26,
	DRAFT_CARS: 27,
	DRAFT_CENTIPEDE_Z: 28,
	DRAFT_DRAG: 29,
	DRAFT_FISHING: 30,
	DRAFT_FROGGER: 31,
	DRAFT_LUNAR_LANDER: 32,
	DRAFT_MISSILE_COMMAND: 33,
	DRAFT_PACHINKO: 34,
	DRAFT_PINBALL: 35,
	DRAFT_PONG: 36,
	DRAFT_QUICK_DRAW: 37,
	DRAFT_RHYTHM_TAP: 38,
	DRAFT_SHUFFLEBOARD: 39,
	DRAFT_SPRINT: 40,
	DRAFT_SUBMARINE: 41,
	DRAFT_TOWER_DEFENSE: 42,
	DRAFT_TREASURE_HUNT: 43,
	DRAFT_TUG_OF_WAR: 44,
	DRAFT_WHACK_A_MOLE: 45,
	DRAFT_HIGHWAY_2D: 46,
	DRAFT_MAZE_2D: 47,
	DRAFT_SHOOTER_2D: 48,
	DRAFT_SNAKE_2D: 49,
	DRAFT_SPACE_INVADERS_2D: 50,
});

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
