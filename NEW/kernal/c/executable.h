#ifndef EXECUTABLE_H
#define EXECUTABLE_H

#include <stdint.h>

struct Executable {
	void (*create)(void);
	void (*loop)(void);
	void (*destroy)(void);
	void (*command)(uint8_t command);

	uint32_t time;
	uint32_t delta;
	uint32_t delay_time;
	uint32_t *pixels;
	uint32_t resolution;
};

#endif
