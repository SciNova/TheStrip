import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Color } from '../../core/Color.js';
import { Command } from '../../core/Command.js';
import { SystemSound } from '../../core/audio/SystemSound.js';

const LanderStage = Object.freeze({ PLAYING: 'PLAYING', RESULT: 'RESULT' });

export class MarsDescender extends Game {
	static BASE_GRAVITY = 0.35;
	static GRAVITY_PER_LEVEL = 0.04;
	static THRUST_ACCEL = 0.9;
	static BASE_FUEL_DRAIN = 0.18;
	static SAFE_LANDING_SPEED = 0.18;
	static GROUND_BAND = 3;
	static MAX_LIVES = 3;

	constructor(system) {
		super('MarsDescender', system);
		this.id = Library.AppID.MARS_DESCENDER;
		this.level = 0;
		this.score = 0;
		this.lives = MarsDescender.MAX_LIVES;
		this._startLevel();
	}

	_startLevel() {
		this.altitude = this.resolution - 1;
		this.velocity = 0.0;
		this.fuel = 1.0;
		this.thrusting = false;
		this.gravity = (MarsDescender.BASE_GRAVITY + this.level * MarsDescender.GRAVITY_PER_LEVEL) * this.resolution;
		this.fuelDrain = MarsDescender.BASE_FUEL_DRAIN * (1 + this.level * 0.05);
		this.stage = LanderStage.PLAYING;
	}

	loop() {
		super.loop();
		const dt = this.system.clock.delta;

		if (this.stage === LanderStage.PLAYING) {
			this._loopPlaying(dt);
		} else {
			if (this.delayTime <= 0.0) {
				if (this.lives <= 0) {
					this.level = 0;
					this.score = 0;
					this.lives = MarsDescender.MAX_LIVES;
				}
				this._startLevel();
			} else {
				this._renderResult();
			}
		}
	}

	_loopPlaying(dt) {
		this.velocity -= this.gravity * dt;
		if (this.thrusting && this.fuel > 0.0) {
			this.velocity += MarsDescender.THRUST_ACCEL * this.resolution * dt;
			this.fuel = Math.max(0.0, this.fuel - this.fuelDrain * dt);
		}

		this.altitude += this.velocity * dt;

		if (this.altitude <= 0.0) {
			this.altitude = 0.0;
			const speed = Math.abs(this.velocity);
			if (speed <= MarsDescender.SAFE_LANDING_SPEED * this.resolution) {
				this.score += 1;
				this.audio.play(SystemSound.CHEERING);
				this.stage = LanderStage.RESULT;
				this.landed = true;
				this.delay(2.0);
			} else {
				this.lives -= 1;
				this.audio.play(SystemSound.BOOING);
				this.stage = LanderStage.RESULT;
				this.landed = false;
				this.delay(2.5);
				if (this.lives <= 0) {
					this.delay(3.5);
				}
			}
		} else if (this.altitude > this.resolution - 1) {
			this.altitude = this.resolution - 1;
			if (this.velocity > 0) {
				this.velocity = 0;
			}
		}

		this._render();
	}

	handleInput(padId, event) {
		if (this.stage !== LanderStage.PLAYING) {
			return;
		}
		if (event.command === Command.UP_PRESS) {
			this.thrusting = true;
		} else if (event.command === Command.UP_RELEASE) {
			this.thrusting = false;
		}
	}

	_render() {
		this.clear();

		const fuelBrightness = 0.08 + 0.3 * this.fuel;
		const bg = Math.floor(0xFF * fuelBrightness);
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = (bg << 16) | (Math.floor(bg * 0.6) << 8);
		}

		for (let i = 0; i < MarsDescender.GROUND_BAND && i < this.resolution; i++) {
			this.pixels[i] = Color.GREEN;
		}

		const pos = Math.round(this.altitude);
		if (pos >= 0 && pos < this.resolution) {
			this.pixels[pos] = Color.WHITE;
		}
		if (this.thrusting && this.fuel > 0.0 && pos + 1 < this.resolution) {
			this.pixels[pos + 1] = Color.ORANGE;
		}
	}

	_renderResult() {
		this.clear();
		const flashOn = Math.floor(this.time * 6) % 2 === 0;
		if (this.landed) {
			const color = flashOn ? Color.GREEN : Color.DARK_GREEN;
			for (let i = 0; i < this.resolution; i++) {
				this.pixels[i] = color;
			}
		} else {
			const lit = Math.min(this.score, this.resolution);
			for (let i = 0; i < lit; i++) {
				this.pixels[i] = Color.DARK_RED;
			}
			if (flashOn) {
				for (let i = 0; i < this.resolution; i++) {
					if (this.pixels[i] === 0) {
						this.pixels[i] = Color.RED;
					}
				}
			}
		}
	}
}
