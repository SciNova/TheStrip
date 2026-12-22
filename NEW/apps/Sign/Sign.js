import { App } from '../App.js';
import { Command } from '../Command.js';
import { Color } from '../Color.js';

const SNAKE_CYCLE_DURATION = 0.5;

const SignMode = {
	LEFT: 0,
	RIGHT: 1,
	HAZARD: 2,
	STOP: 3,
	GO: 4,
};

const SIGN_MODE_COUNT = 5;

export class Sign extends App {
	mode = SignMode.LEFT;
	snakePhase = 0.0;

	setMode(m) {
		this.mode = m;
		this.snakePhase = 0.0;
	}

	playClick() {
	}

	renderSweepZone(startIndex, width, nearEdgeIsHigh) {
		const litCount = Math.floor(this.snakePhase * width);
		for (let i = 0; i < width; i++) {
			const distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
			this.pixels[startIndex + i] = distFromNear < litCount ? Color.ORANGE : Color.BLACK;
		}
	}

	loop() {
		const dt = this.delta * 0.000001;

		const animated = this.mode === SignMode.LEFT || this.mode === SignMode.RIGHT || this.mode === SignMode.HAZARD;
		if (animated) {
			this.snakePhase += dt / SNAKE_CYCLE_DURATION;
			if (this.snakePhase >= 1.0) {
				this.snakePhase -= 1.0;
				this.playClick();
			}
		} else {
			this.snakePhase = 0.0;
		}

		switch (this.mode) {
			case SignMode.LEFT:
				this.renderSweepZone(0, this.resolution, true);
				break;

			case SignMode.RIGHT:
				this.renderSweepZone(0, this.resolution, false);
				break;

			case SignMode.HAZARD: {
				const half = Math.floor(this.resolution / 2);
				this.renderSweepZone(0, half, true);
				this.renderSweepZone(half, this.resolution - half, false);
				break;
			}

			case SignMode.STOP:
				for (let i = 0; i < this.resolution; i++)
					this.pixels[i] = Color.RED;
				break;

			case SignMode.GO:
				for (let i = 0; i < this.resolution; i++)
					this.pixels[i] = Color.GREEN;
				break;
		}
	}

	command(command) {
		switch (command) {
			case Command.RIGHT_PRESS:
			case Command.DOWN_PRESS:
				if (this.mode < SIGN_MODE_COUNT - 1)
					this.setMode(this.mode + 1);
				break;

			case Command.LEFT_PRESS:
			case Command.UP_PRESS:
				if (this.mode > 0)
					this.setMode(this.mode - 1);
				break;
		}
	}
}
