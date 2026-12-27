#pragma once

class DebouncedPin {
public:
	static constexpr float DEBOUNCE_DURATION = 0.0;

	bool state;
	float timestamp;

	DebouncedPin();

	bool process(bool value, float now);
};
