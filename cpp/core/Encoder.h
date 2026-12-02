#pragma once

#include <stdint.h>

enum class EncoderState {
	IDLE,
	DEBOUNCING,
};

enum class EncoderEvent {
	LEFT,
	RIGHT,
};

class Encoder {
public:
	static constexpr float DEBOUNCE_DURATION = 0.0;

	EncoderState state;
	uint8_t rawQuadState;
	uint8_t previousQuadState;
	float clkTimestamp;
	float inputChangeTimestamp;

	Encoder();

	bool update(uint8_t clk, uint8_t direction, float now, EncoderEvent* outEvent);
};
