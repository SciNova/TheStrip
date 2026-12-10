import { Game } from '../../core/Game.js';
import { Library } from '../../core/Library.js';
import { Command } from '../../core/Command.js';
import { Color } from '../../core/Color.js';

const SNAKE_CYCLE_DURATION = 0.5;

const SignMode = Object.freeze({
	LEFT: 0,
	RIGHT: 1,
	HAZARD: 2,
	STOP: 3,
	GO: 4,
});

const MODE_COUNT = Object.keys(SignMode).length;

export class Sign extends Game {
	constructor(system) {
		super('Sign', system);
		this.id = Library.AppID.SIGN;
		this.init();
	}

	init() {
		super.init();
		this.mode = SignMode.LEFT;
		this.snakePhase = 0.0;
	}

	serialize() {
		return {
			mode: this.mode,
			snakePhase: this.snakePhase,
		};
	}

	_setMode(mode) {
		this.mode = mode;
		this.snakePhase = 0.0;
	}

	_playClick() {
		this.audio.playCustom(300, 'SQUARE', 0.04, 0.0, 0.0, 0.3, 0.01);
	}

	// Same outward-from-a-near-edge sweep Signaler.js uses for its turn
	// zones, generalized to whatever zone is passed in.
	_renderSweepZone(startIndex, width, nearEdgeIsHigh) {
		const litCount = Math.floor(this.snakePhase * width);
		for (let i = 0; i < width; i++) {
			const distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
			this.pixels[startIndex + i] = distFromNear < litCount ? Color.ORANGE : Color.BLACK;
		}
	}

	loop() {
		super.loop();
		const dt = this.clock.delta;

		const animated = this.mode === SignMode.LEFT || this.mode === SignMode.RIGHT || this.mode === SignMode.HAZARD;
		if (animated) {
			this.snakePhase += dt / SNAKE_CYCLE_DURATION;
			if (this.snakePhase >= 1.0) {
				this.snakePhase -= 1.0;
				this._playClick();
			}
		} else {
			this.snakePhase = 0.0;
		}

		switch (this.mode) {
			case SignMode.LEFT:
				// Fill grows from the strip's right (high-index) edge toward
				// the left, same leading-edge-of-motion read as Signaler's
				// turn-signal chase.
				this._renderSweepZone(0, this.resolution, true);
				break;

			case SignMode.RIGHT:
				this._renderSweepZone(0, this.resolution, false);
				break;

			case SignMode.HAZARD: {
				const half = Math.floor(this.resolution / 2);
				this._renderSweepZone(0, half, true);
				this._renderSweepZone(half, this.resolution - half, false);
				break;
			}

			case SignMode.STOP:
				for (let i = 0; i < this.resolution; i++) {
					this.pixels[i] = Color.RED;
				}
				break;

			case SignMode.GO:
				for (let i = 0; i < this.resolution; i++) {
					this.pixels[i] = Color.GREEN;
				}
				break;
		}
	}

	handleInput(pad, command) {
		switch (command) {
			case Command.RIGHT_PRESS:
			case Command.DOWN_PRESS:
				if (this.mode < MODE_COUNT - 1) {
					this._setMode(this.mode + 1);
				}
				break;

			case Command.LEFT_PRESS:
			case Command.UP_PRESS:
				if (this.mode > 0) {
					this._setMode(this.mode - 1);
				}
				break;
		}
	}
}
