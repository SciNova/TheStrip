#ifndef AUDIBLE_H
#define AUDIBLE_H

#include <stdint.h>

class Audible {
public:
	static constexpr uint32_t CHEERING = 0;
	static constexpr uint32_t BOOING = 1;

	uint32_t size;
	const int16_t *data;
};

#endif
