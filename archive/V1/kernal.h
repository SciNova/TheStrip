#ifndef KERNAL_H
#define KERNAL_H

#include <stdbool.h>
#include <stdint.h>

#define SAMPLERATE 44100
#define FPS 30

#define SAMPLERATE_INTERVAL (1000000.0f / SAMPLERATE)
#define FPS_INTERVAL (1000000 / FPS)

struct Kernal {
	uint32_t tck;
	uint32_t time;
	uint32_t delta;
	uint32_t strip_timestamp;
	struct {
		uint32_t seconds;
		uint32_t microseconds;
	} uptime;
};

extern struct Kernal kernal;

void kernal_init();
void kernal_loop();

#endif
