#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <stdint.h>

#include "Bar.h"
#include "Signature.h"

struct Movement {
	Signature signature;
	uint32_t pace;
	uint16_t length;
	const Bar *bars;
	const uint8_t *blips;
};

#endif
