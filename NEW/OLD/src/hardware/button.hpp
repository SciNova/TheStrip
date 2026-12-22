#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <stdint.h>

constexpr uint32_t BUTTON_HOLD_DURATION = 5000000; // microseconds

enum class ButtonState {
	IDLE,
	PRESS,
	HOLD,
};

enum class ButtonEvent {
	NONE,
	PRESS,
	RELEASE,
	HOLD,
	HOLDRELEASE,
};

class Button {
public:
	ButtonState state = ButtonState::IDLE;
	uint32_t pressTimestamp = 0;
	bool held = false;

	ButtonEvent process(bool value);
};

#endif
