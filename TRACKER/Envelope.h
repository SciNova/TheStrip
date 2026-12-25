#ifndef ENVELOPE_H
#define ENVELOPE_H

#include <stdint.h>

struct Envelope {
	uint32_t duration = 0;
	uint32_t attack = 0;
	uint32_t decay = 0;
	float sustain = 1;
	uint32_t release = 0;
};

#endif
