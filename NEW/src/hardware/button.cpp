#include "button.hpp"

#include "kernal.hpp"

ButtonEvent Button::process(bool value) {
	uint32_t now = kernal.time;
	if (value && this->state == ButtonState::IDLE) {
		this->state = ButtonState::PRESS;
		this->pressTimestamp = now;
		this->held = false;
		return ButtonEvent::PRESS;
	} else if (!value && (this->state == ButtonState::PRESS || this->state == ButtonState::HOLD)) {
		ButtonEvent event = this->state == ButtonState::HOLD ? ButtonEvent::HOLDRELEASE : ButtonEvent::RELEASE;
		this->state = ButtonState::IDLE;
		return event;
	} else if (this->state == ButtonState::PRESS && !this->held) {
		if ((now - this->pressTimestamp) >= BUTTON_HOLD_DURATION) {
			this->state = ButtonState::HOLD;
			this->held = true;
			return ButtonEvent::HOLD;
		}
	}
	return ButtonEvent::NONE;
}
