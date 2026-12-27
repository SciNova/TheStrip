#ifndef SYS_H
#define SYS_H

#include <stdint.h>

#define FPS 30
#define SAMPLERATE 44100

typedef struct {
	uint32_t seconds;
	uint32_t microseconds;
	uint32_t delta;
} Clock;

struct Sys {
	Clock tick;
	Clock time;
	uint32_t timestamp;
};

extern struct Sys sys;

void sys_init();
uint32_t sys_next(Clock time);
void sys_tick();
void sys_loop();

#endif
