import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Color } from '../../core/Color.js';
import { Command } from '../../core/Command.js';
import { SystemSound } from '../../core/audio/SystemSound.js';

const BarbourulaStage = Object.freeze({ PLAYING: 'PLAYING', LEVEL_COMPLETE: 'LEVEL_COMPLETE', GAMEOVER: 'GAMEOVER' });

export class Barbourula extends Game {
	static BASE_LANES = 8;
	static MAX_LANES = 14;
	static BASE_HAZARD_COUNT = 4;
	static MAX_HAZARD_COUNT = 7;
	static BASE_SPEED = 0.45;
	static SPEED_PER_LANE = 0.03;
	static SPEED_PER_LEVEL = 0.03;
	static ROAD_OBSTACLE_FRACTION = 0.5;
	static RIVER_LOG_FRACTION = 0.7;
	static LATERAL_SPEED = 0.9;
	static MAX_LIVES = 3;

	constructor(system) {
		super('Barbourula', system);
		this.id = Library.AppID.BARBOURULA;
		this.level = 0;
		this.score = 0;
		this.lives = Barbourula.MAX_LIVES;
		this._buildLevel();
	}

	_buildLevel() {
		this.lanes = Math.min(Barbourula.MAX_LANES, Barbourula.BASE_LANES + this.level);
		this._resetCrossing();
		this.stage = BarbourulaStage.PLAYING;
	}

	_resetCrossing() {
		this.lane = 0;
		this.lateral = this.resolution / 2.0;
		this.lateralDir = 0;
	}

	_laneInfo(lane) {
		const isRiver = lane % 2 === 1;
		const hazardCount = Math.min(
			Barbourula.MAX_HAZARD_COUNT,
			Barbourula.BASE_HAZARD_COUNT + Math.floor(this.level / 2)
		);
		const spacing = this.resolution / hazardCount;
		const direction = lane % 4 < 2 ? 1 : -1;
		const speed = (Barbourula.BASE_SPEED + lane * Barbourula.SPEED_PER_LANE + this.level * Barbourula.SPEED_PER_LEVEL) * this.resolution;
		const width = spacing * (isRiver ? Barbourula.RIVER_LOG_FRACTION : Barbourula.ROAD_OBSTACLE_FRACTION);
		const phase = (this.time * speed * direction) % this.resolution;
		return { isRiver, hazardCount, spacing, direction, speed, width, phase };
	}

	loop() {
		super.loop();
		const dt = this.system.clock.delta;

		if (this.stage === BarbourulaStage.PLAYING) {
			this._loopPlaying(dt);
		} else if (this.stage === BarbourulaStage.LEVEL_COMPLETE) {
			if (this.delayTime <= 0.0) {
				this.level += 1;
				this._buildLevel();
			} else {
				this._renderFlash(Color.GREEN, Color.DARK_GREEN);
			}
		} else {
			if (this.delayTime <= 0.0) {
				this.level = 0;
				this.score = 0;
				this.lives = Barbourula.MAX_LIVES;
				this._buildLevel();
			} else {
				this._renderGameOver();
			}
		}
	}

	_loopPlaying(dt) {
		if (this.delayTime > 0.0) {
			this._render();
			return;
		}

		this.lateral += this.lateralDir * Barbourula.LATERAL_SPEED * this.resolution * dt;
		if (this.lateral < 0) {
			this.lateral = 0;
		} else if (this.lateral > this.resolution - 1) {
			this.lateral = this.resolution - 1;
		}

		let died = false;
		if (this.lane > 0 && this.lane < this.lanes - 1) {
			const info = this._laneInfo(this.lane);
			let onSomething = false;
			for (let i = 0; i < info.hazardCount; i++) {
				let pos = (i * info.spacing + info.phase) % this.resolution;
				if (pos < 0) {
					pos += this.resolution;
				}
				let within;
				if (pos + info.width <= this.resolution) {
					within = this.lateral >= pos && this.lateral <= pos + info.width;
				} else {
					within = this.lateral >= pos || this.lateral <= (pos + info.width) % this.resolution;
				}
				if (within) {
					onSomething = true;
					break;
				}
			}
			if (info.isRiver) {
				if (onSomething) {
					this.lateral += info.direction * info.speed * dt;
				} else {
					died = true;
				}
			} else if (onSomething) {
				died = true;
			}
		}

		if (died) {
			this.lives -= 1;
			this.audio.playSynth(SystemSound.WARNING);
			if (this.lives <= 0) {
				this.stage = BarbourulaStage.GAMEOVER;
				this.audio.play(SystemSound.BOOING);
				this.delay(3.0);
			} else {
				this._resetCrossing();
				this.delay(0.6);
			}
		}

		this._render();
	}

	handleInput(padId, event) {
		if (this.stage !== BarbourulaStage.PLAYING) {
			return;
		}
		if (event.command === Command.UP_PRESS) {
			if (this.lane < this.lanes - 1) {
				this.lane += 1;
				this.score += 1;
				this.audio.playSynth(SystemSound.TICK);
				if (this.lane === this.lanes - 1) {
					this.stage = BarbourulaStage.LEVEL_COMPLETE;
					this.audio.play(SystemSound.CHEERING);
					this.delay(2.0);
				}
			}
		} else if (event.command === Command.DOWN_PRESS) {
			if (this.lane > 0) {
				this.lane -= 1;
			}
		} else if (event.command === Command.LEFT_PRESS) {
			this.lateralDir = -1;
		} else if (event.command === Command.RIGHT_PRESS) {
			this.lateralDir = 1;
		} else if (event.command === Command.LEFT_RELEASE) {
			if (this.lateralDir === -1) {
				this.lateralDir = 0;
			}
		} else if (event.command === Command.RIGHT_RELEASE) {
			if (this.lateralDir === 1) {
				this.lateralDir = 0;
			}
		}
	}

	_render() {
		this.clear();

		const progressBrightness = 0.08 + 0.22 * (this.lane / (this.lanes - 1));
		const bg = Math.floor(0xFF * progressBrightness) << 8;
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = bg;
		}

		if (this.lane > 0 && this.lane < this.lanes - 1) {
			const info = this._laneInfo(this.lane);
			const color = info.isRiver ? Color.DARK_ORANGE : Color.ORANGE;
			for (let i = 0; i < info.hazardCount; i++) {
				let pos = (i * info.spacing + info.phase) % this.resolution;
				if (pos < 0) {
					pos += this.resolution;
				}
				const start = Math.floor(pos);
				const len = Math.ceil(info.width);
				for (let k = 0; k < len; k++) {
					const p = (start + k) % this.resolution;
					this.pixels[p] = color;
				}
			}
		}

		const cursor = Math.round(this.lateral);
		if (cursor >= 0 && cursor < this.resolution) {
			this.pixels[cursor] = Color.WHITE;
		}
	}

	_renderFlash(onColor, offColor) {
		this.clear();
		const flashOn = Math.floor(this.time * 6) % 2 === 0;
		const color = flashOn ? onColor : offColor;
		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = color;
		}
	}

	_renderGameOver() {
		this.clear();
		const lit = Math.min(this.score, this.resolution);
		for (let i = 0; i < lit; i++) {
			this.pixels[i] = Color.DARK_RED;
		}
		const flashOn = Math.floor(this.time * 4) % 2 === 0;
		if (flashOn) {
			for (let i = 0; i < this.resolution; i++) {
				if (this.pixels[i] === 0) {
					this.pixels[i] = Color.RED;
				}
			}
		}
	}
}
