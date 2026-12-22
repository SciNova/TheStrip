import { kernal } from '../core/kernal.js';

const HOLD_DURATION = 5000000; // microseconds

export class ButtonState {
	static IDLE = 0;
	static PRESS = 1;
	static HOLD = 2;
}

export class ButtonEvent {
	static NONE = 0;
	static PRESS = 1;
	static RELEASE = 2;
	static HOLD = 3;
	static HOLDRELEASE = 4;
}

export class Button {
	state = ButtonState.IDLE;
	pressTimestamp = 0;
	held = false;

	process(value) {
		const now = kernal.time;
		if (value && this.state === ButtonState.IDLE) {
			this.state = ButtonState.PRESS;
			this.pressTimestamp = now;
			this.held = false;
			return ButtonEvent.PRESS;
		} else if (!value && (this.state === ButtonState.PRESS || this.state === ButtonState.HOLD)) {
			const event = this.state === ButtonState.HOLD ? ButtonEvent.HOLDRELEASE : ButtonEvent.RELEASE;
			this.state = ButtonState.IDLE;
			return event;
		} else if (this.state === ButtonState.PRESS && !this.held) {
			if ((now - this.pressTimestamp) >>> 0 >= HOLD_DURATION) {
				this.state = ButtonState.HOLD;
				this.held = true;
				return ButtonEvent.HOLD;
			}
		}
		return ButtonEvent.NONE;
	}
}
