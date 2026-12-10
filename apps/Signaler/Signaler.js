import { Game } from '../../core/Game.js';
import { Library } from '../../core/Library.js';
import { Command } from '../../core/Command.js';
import { Color } from '../../core/Color.js';
import { Audio } from '../../core/audio/Audio.js';

const SNAKE_CYCLE_DURATION = 0.5;
const CENTER_FRACTION = 0.4;
const REVERSE_CAP_FRACTION = 0.2;
const REVERSE_BEEP_INTERVAL = 1.0;
const REVERSE_BEEP_DURATION = 0.15;
const CLICK_DURATION = 0.04;
const HORN_FREQUENCY = 300;
const HORN_RELEASE = 0.05;
const HORN_CHANNEL = Audio.CHANNELS - 1;

export class Signaler extends Game {
	constructor(system) {
		super('Signaler', system);
		this.id = Library.AppID.SIGNALER;
		this.init();
	}

	init() {
		super.init();
		this.turnState = null;
		this.snakePhase = 0.0;
		this.brakeOn = false;
		this.reverseOn = false;
		this.reverseBeepTimer = 0.0;

		this.centerWidth = Math.round(this.resolution * CENTER_FRACTION);
		this.leftWidth = Math.floor((this.resolution - this.centerWidth) / 2);
		this.rightWidth = this.resolution - this.centerWidth - this.leftWidth;
		this.reverseCapWidth = Math.max(1, Math.round(this.centerWidth * REVERSE_CAP_FRACTION));
	}

	serialize() {
		return {
			turnState: this.turnState,
			snakePhase: this.snakePhase,
			brakeOn: this.brakeOn,
			reverseOn: this.reverseOn,
			reverseBeepTimer: this.reverseBeepTimer,
		};
	}

	_setTurn(state) {
		this.turnState = state;
		this.snakePhase = 0.0;
	}

	_playClick() {
		this.audio.playCustom(300, 'SQUARE', CLICK_DURATION, 0.0, 0.0, 0.3, 0.01);
	}

	_playReverseBeep() {
		this.audio.playCustom(1800, 'SQUARE', REVERSE_BEEP_DURATION, 0.0, 0.0, 1.0, 0.02);
	}

	// Lights the zone's pixels progressively from the edge nearest the
	// center bar outward to the tip as snakePhase goes 0->1, same sweep
	// direction on both sides so left/right/hazard all read as one
	// consistent "outward" chase.
	_renderTurnZone(startIndex, width, nearEdgeIsHigh) {
		const litCount = Math.floor(this.snakePhase * width);
		for (let i = 0; i < width; i++) {
			const distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
			this.pixels[startIndex + i] = distFromNear < litCount ? Color.ORANGE : Color.BLACK;
		}
	}

	loop() {
		super.loop();
		const dt = this.clock.delta;

		if (this.turnState !== null) {
			this.snakePhase += dt / SNAKE_CYCLE_DURATION;
			if (this.snakePhase >= 1.0) {
				this.snakePhase -= 1.0;
				this._playClick();
			}
		} else {
			this.snakePhase = 0.0;
		}

		if (this.reverseOn) {
			this.reverseBeepTimer += dt;
			if (this.reverseBeepTimer >= REVERSE_BEEP_INTERVAL) {
				this.reverseBeepTimer -= REVERSE_BEEP_INTERVAL;
				this._playReverseBeep();
			}
		} else {
			this.reverseBeepTimer = 0.0;
		}

		const leftActive = this.turnState === 'LEFT' || this.turnState === 'HAZARD';
		const rightActive = this.turnState === 'RIGHT' || this.turnState === 'HAZARD';

		if (leftActive) {
			this._renderTurnZone(0, this.leftWidth, true);
		} else {
			for (let i = 0; i < this.leftWidth; i++) {
				this.pixels[i] = Color.BLACK;
			}
		}

		const centerStart = this.leftWidth;
		const centerColor = this.brakeOn ? Color.RED : Color.DARK_RED;
		for (let i = 0; i < this.centerWidth; i++) {
			this.pixels[centerStart + i] = centerColor;
		}
		if (this.reverseOn) {
			for (let i = 0; i < this.reverseCapWidth; i++) {
				this.pixels[centerStart + i] = Color.WHITE;
				this.pixels[centerStart + this.centerWidth - 1 - i] = Color.WHITE;
			}
		}

		const rightStart = this.leftWidth + this.centerWidth;
		if (rightActive) {
			this._renderTurnZone(rightStart, this.rightWidth, false);
		} else {
			for (let i = 0; i < this.rightWidth; i++) {
				this.pixels[rightStart + i] = Color.BLACK;
			}
		}
	}

	handleInput(pad, command) {
		switch (command) {
			case Command.LEFT_PRESS:
				this._setTurn(this.turnState === 'LEFT' ? null : 'LEFT');
				break;

			case Command.RIGHT_PRESS:
				this._setTurn(this.turnState === 'RIGHT' ? null : 'RIGHT');
				break;

			case Command.FIRE2_PRESS:
				this._setTurn(this.turnState === 'HAZARD' ? null : 'HAZARD');
				break;

			case Command.DOWN_PRESS:
				this.brakeOn = true;
				break;

			case Command.DOWN_RELEASE:
				this.brakeOn = false;
				break;

			case Command.UP_PRESS:
				this.reverseOn = !this.reverseOn;
				if (!this.reverseOn) {
					this.reverseBeepTimer = 0.0;
				}
				break;

			case Command.FIRE_PRESS:
				this.audio.playCustom(HORN_FREQUENCY, 'SQUARE', null, 0.0, 0.0, 1.0, HORN_RELEASE,
					null, null, null, null, null, null, HORN_CHANNEL);
				break;

			case Command.FIRE_RELEASE:
				this.audio.noteOff(HORN_CHANNEL);
				break;
		}
	}
}
