#ifndef LFO_H
#define LFO_H

#include <stdint.h>

#include "Wave.h"

struct LFO {
	uint8_t form = Wave::NONE;
	float spin = 0;
	uint8_t destination = PITCH;
	float amount = 0;

	static constexpr uint8_t PITCH = 0;
	static constexpr uint8_t VOLUME = 1;
	static constexpr uint8_t CUTOFF = 2;
};

#endif
