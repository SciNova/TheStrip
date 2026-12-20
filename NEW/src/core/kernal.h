#ifndef KERNAL_H
#define KERNAL_H

#include <stdbool.h>
#include <stdint.h>

#include "common.h"

#define SAMPLERATE_INTERVAL (1000000.0f / SAMPLERATE)
#define FPS_INTERVAL (1000000 / FPS)

#define RESOLUTION 120

typedef struct {
	uint8_t dummy;
	uint8_t r;
	uint8_t g;
	uint8_t b;
} Pixel;

enum SystemState {
	SYSTEM_STATE_OFF,
	SYSTEM_STATE_MENU,
	SYSTEM_STATE_APP,
};

struct Kernal {
	uint32_t tck_;
	uint32_t refresh_;
	uint32_t time;
	uint32_t delta;
	struct {
		uint32_t seconds;
		uint32_t microseconds;
	} uptime;
	enum SystemState state;
	bool paused;
	Pixel pixels[RESOLUTION];
	uint32_t resolution;
	uint32_t seed;
};

extern struct Kernal kernal;

void kernal_init(uint32_t seed);
void kernal_loop();
void kernal_command(uint8_t command);
float kernal_rnd();

#endif
