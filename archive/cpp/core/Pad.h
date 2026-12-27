#pragma once

#include <stdint.h>

class System;

class Pad {
public:
	System& system;
	uint8_t id;

	Pad(System& system, uint8_t id);
};
