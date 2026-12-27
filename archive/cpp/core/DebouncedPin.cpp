#include "DebouncedPin.h"

DebouncedPin::DebouncedPin() {
	state = false;
	timestamp = 0.0;
}

bool DebouncedPin::process(bool value, float now) {
	if (value != state) {
		timestamp = now;
	}
	if ((now - timestamp) >= DEBOUNCE_DURATION && value != state) {
		state = value;
	}
	return state;
}
