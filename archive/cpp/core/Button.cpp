#include "Button.h"
#include "System.h"

Button::Button(System& system) : system(system) {
	state = ButtonState::IDLE;
	pressTimestamp = 0.0;
	held = false;
}

bool Button::process(bool value, ButtonEvent* outEvent) {
	float now = system.clock.time;
	if (value && state == ButtonState::IDLE) {
		state = ButtonState::PRESS;
		pressTimestamp = now;
		held = false;
		*outEvent = ButtonEvent::PRESS;
		return true;
	} else if (!value && (state == ButtonState::PRESS || state == ButtonState::HOLD)) {
		ButtonEvent event = state == ButtonState::HOLD ? ButtonEvent::HOLDRELEASE : ButtonEvent::RELEASE;
		state = ButtonState::IDLE;
		*outEvent = event;
		return true;
	} else if (state == ButtonState::PRESS && !held) {
		if ((now - pressTimestamp) >= HOLD_DURATION) {
			state = ButtonState::HOLD;
			held = true;
			*outEvent = ButtonEvent::HOLD;
			return true;
		}
	}
	return false;
}
