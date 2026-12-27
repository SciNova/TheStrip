import { Game } from '../../core/Game.js';
import { Library } from '../../../var/v0/Library.js';
import { Color } from '../../core/Color.js';
import { Command } from '../../core/Command.js';
import { SystemSound } from '../../core/audio/SystemSound.js';
import { Square } from '../../core/graphics/Square.js';
import { EdgeMode } from '../../core/graphics/EdgeMode.js';

const Stage = Object.freeze({ IDLE: 'IDLE', ROLLING: 'ROLLING' });

const FACES = [
	[Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE,
	 Color.WHITE, Color.WHITE, 0, Color.WHITE, Color.WHITE,
	 Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE],

	[Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE,
	 0, Color.WHITE, Color.WHITE, Color.WHITE, 0,
	 Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE],

	[Color.WHITE, Color.WHITE, Color.WHITE, 0, Color.WHITE,
	 Color.WHITE, Color.WHITE, 0, Color.WHITE, Color.WHITE,
	 Color.WHITE, 0, Color.WHITE, Color.WHITE, Color.WHITE],

	[Color.WHITE, Color.WHITE, 0, Color.WHITE, 0,
	 Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE, Color.WHITE,
	 0, Color.WHITE, 0, Color.WHITE, Color.WHITE],

	[Color.WHITE, Color.WHITE, 0, Color.WHITE, 0,
	 Color.WHITE, Color.WHITE, 0, Color.WHITE, Color.WHITE,
	 0, Color.WHITE, 0, Color.WHITE, Color.WHITE],

	[Color.WHITE, 0, Color.WHITE, 0, Color.WHITE,
	 0, Color.WHITE, Color.WHITE, Color.WHITE, 0,
	 Color.WHITE, 0, Color.WHITE, 0, Color.WHITE],
];

class Dice extends Square {
	constructor(game) {
		super(game, FACES);
	}
}

// Largest n (up to cap) whose n faces plus (n-1) inter-die gaps of at
// least minGap each still fit the strip - edge margins get whatever's
// left over and have no minimum, since there's no neighboring die at
// the strip's own ends to confuse a thin gap with a face's dot.
function computeMaxDice(resolution, faceSize, minGap, cap) {
	let max = 0;
	for (let n = 1; n <= cap; n++) {
		const required = n * faceSize + (n - 1) * minGap;
		if (resolution >= required) {
			max = n;
		} else {
			break;
		}
	}
	return max;
}

export class Cubes extends Game {
	static MIN_SPEED = 4.0;
	static MAX_SPEED = 10.0;
	static MIN_DURATION = 0.5;
	static MAX_DURATION = 2.0;
	static DECELERATION = 6.0;
	static DICE_FACE_SIZE = 15;
	static MIN_GAP = 2;
	static MAX_DICE = 5;

	constructor(system) {
		super('Cubes', system);
		this.id = Library.AppID.CUBES;
		this.init();
	}

	init() {
		super.init();
		this.maxCount = computeMaxDice(this.resolution, Cubes.DICE_FACE_SIZE, Cubes.MIN_GAP, Cubes.MAX_DICE);
		this.count = this.maxCount > 0 ? 1 : 0;

		this.dice = [];
		this.speed = [];
		this.remaining = [];
		this.lastFace = [];
		for (let i = 0; i < Cubes.MAX_DICE; i++) {
			const die = new Dice(this);
			this.dice.push(die);
			this.speed.push(0.0);
			this.remaining.push(0.0);
			this.lastFace.push(Math.floor(die.rotation * 6));
		}
		this.stage = Stage.IDLE;
	}

	_stopped(i) {
		return this.speed[i] === 0 && this.remaining[i] <= 0;
	}

	loop() {
		super.loop();
		const dt = this.system.clock.delta;

		if (this.stage === Stage.ROLLING) {
			let allStopped = true;
			for (let i = 0; i < this.count; i++) {
				if (this.remaining[i] > 0) {
					this.dice[i].rotation = (this.dice[i].rotation + this.speed[i] * dt) % 1.0;
					this.remaining[i] -= dt;
					allStopped = false;
				} else if (this.speed[i] > 0) {
					this.speed[i] = Math.max(this.speed[i] - Cubes.DECELERATION * dt, 0);
					if (this.speed[i] === 0) {
						this.dice[i].rotation = Math.round(this.dice[i].rotation * 6) / 6.0;
						this.audio.play(SystemSound.CHECKPOINT);
					} else {
						this.dice[i].rotation = (this.dice[i].rotation + this.speed[i] * dt) % 1.0;
						allStopped = false;
					}
				}

				const face = Math.floor(this.dice[i].rotation * 6) % 6;
				if (face !== this.lastFace[i]) {
					this.lastFace[i] = face;
					this.audio.play(SystemSound.TICK);
				}
			}

			if (allStopped) {
				this.stage = Stage.IDLE;
			}
		}

		for (let i = 0; i < this.resolution; i++) {
			this.pixels[i] = Color.DARK_GREEN;
		}

		if (this.count > 0) {
			const n = this.count;
			const faceSize = Cubes.DICE_FACE_SIZE;
			const halfFace = (faceSize - 1) / 2;
			const baseRequired = n * faceSize + (n - 1) * Cubes.MIN_GAP;
			const slack = Math.max(0, this.resolution - baseRequired);
			const share = slack / (n + 1);
			const strideAfterDie = faceSize + Cubes.MIN_GAP + share;

			const positions = [];
			let cursor = share;
			for (let k = 0; k < n; k++) {
				positions.push(Math.round(cursor + halfFace));
				cursor += strideAfterDie;
			}

			for (let k = 0; k < n; k++) {
				this.dice[k].update();
			}

			// Draw still-rolling dice first, stopped ones last, so a
			// mirrored overflow from a moving neighbor never paints over
			// an already-settled face.
			for (let k = 0; k < n; k++) {
				if (!this._stopped(k)) {
					this.dice[k].render(positions[k], EdgeMode.MIRROR);
				}
			}
			for (let k = 0; k < n; k++) {
				if (this._stopped(k)) {
					this.dice[k].render(positions[k], EdgeMode.MIRROR);
				}
			}
		}
	}

	handleInput(pad, command) {
		switch (command) {
			case Command.LEFT_PRESS:
				if (this.stage === Stage.IDLE && this.maxCount > 0) {
					this.count = Math.max(1, this.count - 1);
				}
				break;

			case Command.RIGHT_PRESS:
				if (this.stage === Stage.IDLE && this.maxCount > 0) {
					this.count = Math.min(this.maxCount, this.count + 1);
				}
				break;

			default:
				if (this.stage === Stage.IDLE && Command.isGameCommand(command)) {
					for (let i = 0; i < this.count; i++) {
						this.speed[i] = Cubes.MIN_SPEED + this.system.random() * (Cubes.MAX_SPEED - Cubes.MIN_SPEED);
						this.remaining[i] = Cubes.MIN_DURATION + this.system.random() * (Cubes.MAX_DURATION - Cubes.MIN_DURATION);
					}
					this.stage = Stage.ROLLING;
				}
				break;
		}
	}
}
