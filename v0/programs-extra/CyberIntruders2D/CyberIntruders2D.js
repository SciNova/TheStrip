import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Color } from '../../core/Color.js';
import { Command } from '../../core/Command.js';
import { SystemSound } from '../../core/audio/SystemSound.js';

const InvadersStage = Object.freeze({ PLAYING: 'PLAYING', LEVEL_COMPLETE: 'LEVEL_COMPLETE', GAMEOVER: 'GAMEOVER' });

export class CyberIntruders2D extends Game {
	static BASE_COLS = 6;
	static MAX_COLS = 10;
	static LANE_HALF_WIDTH = 1.0;
	static SPAWN_Z = 9.0;
	static CRASH_Z = 0.3;
	static BASE_DESCENT_SPEED = 0.05;
	static DESCENT_PER_LEVEL = 0.15;
	static DESCENT_STEP = 0.35;
	static MARCH_SPEED = 0.6;
	static MARCH_RANGE = 0.4;
	static TURRET_SPEED = 0.9;
	static PLAYER_BULLET_SPEED = 5.0;
	static ENEMY_BULLET_SPEED = 2.2;
	static HIT_TOLERANCE = 0.18;
	static PLAYER_HIT_TOLERANCE = 0.14;
	static Z_HIT_WINDOW = 0.4;
	static MAX_BULLET_RANGE = 10.0;
	static ENEMY_FIRE_MIN = 1.2;
	static ENEMY_FIRE_MAX = 3.0;
	static MAX_LIVES = 3;
	static FOCAL_LENGTH_FACTOR = 0.5;
	static FIRE_COOLDOWN = 0.25;

	constructor(system) {
		super('CyberIntruders2D', system);
		this.id = Library.AppID.CYBER_INTRUDERS_2D;
		this.level = 0;
		this.score = 0;
		this.lives = CyberIntruders2D.MAX_LIVES;
		this._buildLevel();
	}

	_buildLevel() {
		const cols = Math.min(CyberIntruders2D.MAX_COLS, CyberIntruders2D.BASE_COLS + this.level);
		this.laneHalf = CyberIntruders2D.LANE_HALF_WIDTH * this.resolution;
		const spread = this.laneHalf * 0.8;
		const spacing = cols > 1 ? (2 * spread) / (cols - 1) : 0;

		this.enemies = [];
		for (let i = 0; i < cols; i++) {
			this.enemies.push({
				baseX: -spread + i * spacing,
				alive: true,
				fireCooldown: CyberIntruders2D.ENEMY_FIRE_MIN + this.system.random() * (CyberIntruders2D.ENEMY_FIRE_MAX - CyberIntruders2D.ENEMY_FIRE_MIN),
			});
		}

		const floorZ = CyberIntruders2D.CRASH_Z * this.resolution * 3.0;
		this.formationZ = Math.max(floorZ, (CyberIntruders2D.SPAWN_Z - this.level * 0.4) * this.resolution);
		this.formationOffsetX = 0.0;
		this.formationDir = 1;
		this.descentSpeed = CyberIntruders2D.BASE_DESCENT_SPEED * this.resolution * (1 + this.level * CyberIntruders2D.DESCENT_PER_LEVEL);

		this.turretX = 0.0;
		this.turretDir = 0;
		this.fireCooldown = 0.0;
		this.playerBullets = [];
		this.enemyBullets = [];
		this.stage = InvadersStage.PLAYING;
	}

	_project(x, z) {
		const focalLength = this.resolution * CyberIntruders2D.FOCAL_LENGTH_FACTOR;
		const stripPos = this.resolution / 2 + (x / z) * focalLength;
		let scale = focalLength / z;
		if (scale > 2.5) {
			scale = 2.5;
		}
		return { stripPos, scale };
	}

	loop() {
		super.loop();
		const dt = this.system.clock.delta;

		if (this.stage === InvadersStage.PLAYING) {
			this._loopPlaying(dt);
		} else if (this.stage === InvadersStage.LEVEL_COMPLETE) {
			if (this.delayTime <= 0.0) {
				this.level += 1;
				this._buildLevel();
			} else {
				this._renderLevelComplete();
			}
		} else {
			if (this.delayTime <= 0.0) {
				this.level = 0;
				this.score = 0;
				this.lives = CyberIntruders2D.MAX_LIVES;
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

		this.turretX += this.turretDir * CyberIntruders2D.TURRET_SPEED * this.resolution * dt;
		if (this.turretX < -this.laneHalf * 0.85) {
			this.turretX = -this.laneHalf * 0.85;
		} else if (this.turretX > this.laneHalf * 0.85) {
			this.turretX = this.laneHalf * 0.85;
		}

		if (this.fireCooldown > 0.0) {
			this.fireCooldown -= dt;
		}

		this.formationOffsetX += this.formationDir * CyberIntruders2D.MARCH_SPEED * this.resolution * dt;
		const range = CyberIntruders2D.MARCH_RANGE * this.resolution;
		if (this.formationOffsetX > range) {
			this.formationOffsetX = range;
			this.formationDir = -1;
			this.formationZ -= CyberIntruders2D.DESCENT_STEP * this.resolution;
		} else if (this.formationOffsetX < -range) {
			this.formationOffsetX = -range;
			this.formationDir = 1;
			this.formationZ -= CyberIntruders2D.DESCENT_STEP * this.resolution;
		}
		this.formationZ -= this.descentSpeed * dt;

		for (const enemy of this.enemies) {
			if (!enemy.alive) {
				continue;
			}
			enemy.fireCooldown -= dt;
			if (enemy.fireCooldown <= 0.0) {
				this.enemyBullets.push({ x: enemy.baseX + this.formationOffsetX, z: this.formationZ });
				enemy.fireCooldown = CyberIntruders2D.ENEMY_FIRE_MIN + this.system.random() * (CyberIntruders2D.ENEMY_FIRE_MAX - CyberIntruders2D.ENEMY_FIRE_MIN);
			}
		}

		const hitTolerance = CyberIntruders2D.HIT_TOLERANCE * this.resolution;
		const zWindow = CyberIntruders2D.Z_HIT_WINDOW * this.resolution;
		const maxRange = CyberIntruders2D.MAX_BULLET_RANGE * this.resolution;
		const playerSurvivors = [];
		for (const bullet of this.playerBullets) {
			bullet.z += CyberIntruders2D.PLAYER_BULLET_SPEED * this.resolution * dt;

			let consumed = false;
			if (Math.abs(bullet.z - this.formationZ) < zWindow) {
				for (const enemy of this.enemies) {
					if (!enemy.alive) {
						continue;
					}
					const currentX = enemy.baseX + this.formationOffsetX;
					if (Math.abs(bullet.x - currentX) < hitTolerance) {
						enemy.alive = false;
						this.score += 1;
						this.audio.playSynth(SystemSound.EXPLOSION);
						consumed = true;
						break;
					}
				}
			}
			if (!consumed && bullet.z < maxRange) {
				playerSurvivors.push(bullet);
			}
		}
		this.playerBullets = playerSurvivors;

		const crashZ = CyberIntruders2D.CRASH_Z * this.resolution;
		const playerTolerance = CyberIntruders2D.PLAYER_HIT_TOLERANCE * this.resolution;
		const enemySurvivors = [];
		let playerHit = false;
		for (const bullet of this.enemyBullets) {
			bullet.z -= CyberIntruders2D.ENEMY_BULLET_SPEED * this.resolution * dt;
			if (bullet.z <= crashZ) {
				if (Math.abs(bullet.x - this.turretX) < playerTolerance) {
					playerHit = true;
				}
			} else {
				enemySurvivors.push(bullet);
			}
		}
		this.enemyBullets = enemySurvivors;

		if (playerHit) {
			this.lives -= 1;
			this.audio.playSynth(SystemSound.WARNING);
			if (this.lives <= 0) {
				this.stage = InvadersStage.GAMEOVER;
				this.audio.play(SystemSound.BOOING);
				this.delay(3.0);
				this._render();
				return;
			}
		}

		const anyAlive = this.enemies.some((e) => e.alive);
		if (anyAlive && this.formationZ <= crashZ) {
			this.stage = InvadersStage.GAMEOVER;
			this.audio.play(SystemSound.BOOING);
			this.delay(3.0);
		} else if (!anyAlive) {
			this.stage = InvadersStage.LEVEL_COMPLETE;
			this.audio.play(SystemSound.CHEERING);
			this.delay(2.0);
		}

		this._render();
	}

	_fire() {
		if (this.fireCooldown > 0.0) {
			return;
		}
		this.fireCooldown = CyberIntruders2D.FIRE_COOLDOWN;
		this.playerBullets.push({ x: this.turretX, z: this.resolution * 0.05 });
		this.audio.playSynth(SystemSound.SHOOT);
	}

	_render() {
		this.clear();

		if (this.formationZ > 0) {
			for (let i = 0; i < this.enemies.length; i++) {
				const enemy = this.enemies[i];
				if (!enemy.alive) {
					continue;
				}
				const currentX = enemy.baseX + this.formationOffsetX;
				const { stripPos, scale } = this._project(currentX, this.formationZ);
				const size = Math.max(1, Math.round(3 * scale));
				const half = Math.floor(size / 2);
				const center = Math.round(stripPos);
				const color = i % 2 === 0 ? Color.GREEN : Color.CYAN;
				for (let p = -half; p <= half; p++) {
					const pos = center + p;
					if (pos >= 0 && pos < this.resolution) {
						this.pixels[pos] = color;
					}
				}
			}
		}

		for (const bullet of this.playerBullets) {
			if (bullet.z <= 0) {
				continue;
			}
			const { stripPos } = this._project(bullet.x, bullet.z);
			const pos = Math.round(stripPos);
			if (pos >= 0 && pos < this.resolution) {
				this.pixels[pos] = Color.WHITE;
			}
		}

		for (const bullet of this.enemyBullets) {
			if (bullet.z <= 0) {
				continue;
			}
			const { stripPos } = this._project(bullet.x, bullet.z);
			const pos = Math.round(stripPos);
			if (pos >= 0 && pos < this.resolution) {
				this.pixels[pos] = Color.ORANGE;
			}
		}

		const turretStripPos = this.resolution / 2 + (this.turretX / this.laneHalf) * (this.resolution / 2) * 0.9;
		const turretCenter = Math.round(turretStripPos);
		for (let i = -1; i <= 1; i++) {
			const pos = turretCenter + i;
			if (pos >= 0 && pos < this.resolution) {
				this.pixels[pos] = Color.SILVER;
			}
		}
	}

	_renderLevelComplete() {
		this.clear();
		const flashOn = Math.floor(this.time * 6) % 2 === 0;
		const color = flashOn ? Color.GREEN : Color.DARK_GREEN;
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

	handleInput(padId, event) {
		if (this.stage !== InvadersStage.PLAYING) {
			return;
		}
		if (event.command === Command.LEFT_PRESS) {
			this.turretDir = -1;
		} else if (event.command === Command.RIGHT_PRESS) {
			this.turretDir = 1;
		} else if (event.command === Command.LEFT_RELEASE) {
			if (this.turretDir === -1) {
				this.turretDir = 0;
			}
		} else if (event.command === Command.RIGHT_RELEASE) {
			if (this.turretDir === 1) {
				this.turretDir = 0;
			}
		} else if (event.command === Command.FIRE_PRESS) {
			this._fire();
		}
	}
}
