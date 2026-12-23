#ifndef KERNAL_H
#define KERNAL_H

#include <stdbool.h>
#include <stdint.h>

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t GETTIME();
extern float RANDOM();
extern void SEED(uint32_t value);
extern float MIN(float x, float y);
extern float MAX(float x, float y);
extern float ABS(float x);
extern float ROUND(float x);
extern void RENDER();
#ifdef HAS_WIRED_PADS
extern void READ_BUTTONS();
#endif

#define SAMPLERATE_INTERVAL (1000000.0f / SAMPLERATE)
#define FPS_INTERVAL (1000000 / FPS)

enum KernalState {
	KERNAL_STATE_OFF,
	KERNAL_STATE_LAUNCHER,
	KERNAL_STATE_PROGRAM,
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
	enum KernalState state;
	bool paused;
	uint32_t pixels[RESOLUTION];
	uint32_t resolution;
};

extern struct Kernal kernal;

void kernal_init();
void kernal_loop();
void kernal_command(uint8_t command);

struct Program;
extern struct Program *program;

#ifdef __cplusplus
}
#endif

#endif
