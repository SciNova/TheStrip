#ifndef UROBOROS_H
#define UROBOROS_H

#include <stdint.h>

#include "config.h"

class Uroboros {
public:
	int16_t samples[UROBOROS_SIZE] = {};
	volatile uint32_t head = 0;
	volatile uint32_t tail = 0;

	void write(float sample);
};

#endif
