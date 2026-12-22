#include "button.h"

#include "kernal.h"

enum ButtonEvent button_process(Button *button, bool value) {
	uint32_t now = kernal.time;
	if (value && button->state == BUTTON_STATE_IDLE) {
		button->state = BUTTON_STATE_PRESS;
		button->press_timestamp = now;
		button->held = false;
		return BUTTON_EVENT_PRESS;
	} else if (!value && (button->state == BUTTON_STATE_PRESS || button->state == BUTTON_STATE_HOLD)) {
		enum ButtonEvent event = button->state == BUTTON_STATE_HOLD ? BUTTON_EVENT_HOLDRELEASE : BUTTON_EVENT_RELEASE;
		button->state = BUTTON_STATE_IDLE;
		return event;
	} else if (button->state == BUTTON_STATE_PRESS && !button->held) {
		if ((now - button->press_timestamp) >= BUTTON_HOLD_DURATION) {
			button->state = BUTTON_STATE_HOLD;
			button->held = true;
			return BUTTON_EVENT_HOLD;
		}
	}
	return BUTTON_EVENT_NONE;
}
