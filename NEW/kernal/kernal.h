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
	uint32_t pixels[RESOLUTION];
	uint32_t resolution;
};

extern struct Kernal kernal;

void kernal_init();
void kernal_loop();
void kernal_command(uint8_t command);

struct Application {
	uint32_t time;
	uint32_t delta;
	uint32_t delay_time;
	void (*init)(void);
	void (*loop)(void);
	void (*command)(uint8_t);
};

extern struct Application application;

#ifdef __cplusplus
}
#endif

#endif
