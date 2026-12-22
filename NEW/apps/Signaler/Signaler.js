import { App } from '../App.js';
import { Command } from '../Command.js';
import { Color } from '../Color.js';

const SNAKE_CYCLE_DURATION = 0.5;
const CENTER_FRACTION = 0.4;
const REVERSE_CAP_FRACTION = 0.2;
const REVERSE_BEEP_INTERVAL = 1.0;

const TurnState = {
	NONE: 0,
	LEFT: 1,
	RIGHT: 2,
	HAZARD: 3,
};

export class Signaler extends App {
	turnState = TurnState.NONE;
	snakePhase = 0.0;
	brakeOn = false;
	reverseOn = false;
	reverseBeepTimer = 0.0;

	centerWidth;
	leftWidth;
	rightWidth;
	reverseCapWidth;

	constructor() {
		super();
		this.centerWidth = Math.round(this.resolution * CENTER_FRACTION);
		this.leftWidth = Math.floor((this.resolution - this.centerWidth) / 2);
		this.rightWidth = this.resolution - this.centerWidth - this.leftWidth;
		this.reverseCapWidth = Math.max(1, Math.round(this.centerWidth * REVERSE_CAP_FRACTION));
	}

	setTurn(state) {
		this.turnState = state;
		this.snakePhase = 0.0;
	}

	playClick() {
	}

	playReverseBeep() {
	}

	renderTurnZone(startIndex, width, nearEdgeIsHigh) {
		const litCount = Math.floor(this.snakePhase * width);
		for (let i = 0; i < width; i++) {
			const distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
			this.pixels[startIndex + i] = distFromNear < litCount ? Color.ORANGE : Color.BLACK;
		}
	}

	loop() {
		const dt = this.delta * 0.000001;

		if (this.turnState !== TurnState.NONE) {
			this.snakePhase += dt / SNAKE_CYCLE_DURATION;
			if (this.snakePhase >= 1.0) {
				this.snakePhase -= 1.0;
				this.playClick();
			}
		} else {
			this.snakePhase = 0.0;
		}

		if (this.reverseOn) {
			this.reverseBeepTimer += dt;
			if (this.reverseBeepTimer >= REVERSE_BEEP_INTERVAL) {
				this.reverseBeepTimer -= REVERSE_BEEP_INTERVAL;
				this.playReverseBeep();
			}
		} else {
			this.reverseBeepTimer = 0.0;
		}

		const leftActive = this.turnState === TurnState.LEFT || this.turnState === TurnState.HAZARD;
		const rightActive = this.turnState === TurnState.RIGHT || this.turnState === TurnState.HAZARD;

		if (leftActive) {
			this.renderTurnZone(0, this.leftWidth, true);
		} else {
			for (let i = 0; i < this.leftWidth; i++)
				this.pixels[i] = Color.BLACK;
		}

		const centerStart = this.leftWidth;
		const centerColor = this.brakeOn ? Color.RED : Color.DARK_RED;
		for (let i = 0; i < this.centerWidth; i++)
			this.pixels[centerStart + i] = centerColor;

		if (this.reverseOn) {
			for (let i = 0; i < this.reverseCapWidth; i++) {
				this.pixels[centerStart + i] = Color.WHITE;
				this.pixels[centerStart + this.centerWidth - 1 - i] = Color.WHITE;
			}
		}

		const rightStart = this.leftWidth + this.centerWidth;
		if (rightActive) {
			this.renderTurnZone(rightStart, this.rightWidth, false);
		} else {
			for (let i = 0; i < this.rightWidth; i++)
				this.pixels[rightStart + i] = Color.BLACK;
		}
	}

	command(command) {
		switch (command) {
			case Command.LEFT_PRESS:
				this.setTurn(this.turnState === TurnState.LEFT ? TurnState.NONE : TurnState.LEFT);
				break;

			case Command.RIGHT_PRESS:
				this.setTurn(this.turnState === TurnState.RIGHT ? TurnState.NONE : TurnState.RIGHT);
				break;

			case Command.FIRE2_PRESS:
				this.setTurn(this.turnState === TurnState.HAZARD ? TurnState.NONE : TurnState.HAZARD);
				break;

			case Command.DOWN_PRESS:
				this.brakeOn = true;
				break;

			case Command.DOWN_RELEASE:
				this.brakeOn = false;
				break;

			case Command.UP_PRESS:
				this.reverseOn = !this.reverseOn;
				if (!this.reverseOn)
					this.reverseBeepTimer = 0.0;
				break;

			case Command.FIRE_PRESS:
				break;

			case Command.FIRE_RELEASE:
				break;
		}
	}
}
