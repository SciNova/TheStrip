#ifndef APPLICATION_H
#define APPLICATION_H

#include <stdint.h>

struct Application {
	uint32_t time;
	uint32_t delta;
	uint32_t delay_time;
	float phase;
};

extern struct Application application;

void application_init();
void application_loop();

#endif
