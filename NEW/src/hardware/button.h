#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>
#include <stdint.h>

#define BUTTON_HOLD_DURATION 5000000 // microseconds

enum ButtonState {
	BUTTON_STATE_IDLE,
	BUTTON_STATE_PRESS,
	BUTTON_STATE_HOLD,
};

enum ButtonEvent {
	BUTTON_EVENT_NONE,
	BUTTON_EVENT_PRESS,
	BUTTON_EVENT_RELEASE,
	BUTTON_EVENT_HOLD,
	BUTTON_EVENT_HOLDRELEASE,
};

typedef struct {
	enum ButtonState state;
	uint32_t press_timestamp;
	bool held;
} Button;

enum ButtonEvent button_process(Button *button, bool value);

#endif
