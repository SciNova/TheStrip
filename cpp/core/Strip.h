#pragma once

#include <stdint.h>

class Strip {
public:
	uint8_t length;
	uint32_t* pixels;

	Strip(uint8_t length);

	void clear();
};
