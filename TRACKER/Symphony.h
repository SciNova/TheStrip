#ifndef SYMPHONY_H
#define SYMPHONY_H

#include <stdint.h>

#include "Movement.h"
#include "Signature.h"

struct Blip;

struct Symphony {
	Signature signature;
	uint32_t pace;
	uint16_t length;
	const uint8_t *order;
	uint8_t numMovements;
	const Movement *movements;
	uint8_t numBlips;
	const Blip *blips;
};

#endif
