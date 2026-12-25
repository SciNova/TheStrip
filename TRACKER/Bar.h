#ifndef BAR_H
#define BAR_H

#include <stdint.h>

#include "Part.h"
#include "Signature.h"

struct Bar {
	Signature signature;
	uint32_t pace;
	uint8_t length;
	const Part *parts;
};

#endif
