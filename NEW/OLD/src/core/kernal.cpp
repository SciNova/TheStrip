#include "kernal.hpp"

#include <math.h>
#include <stdlib.h>

#include "application.hpp"
#include "input.hpp"

extern uint32_t GETTIME();

Kernal kernal;

void Kernal::init(uint32_t seed) {
	this->tck = GETTIME();
	this->time = this->tck;
	this->refresh = this->tck;
	this->uptime.seconds = 0;
	this->uptime.microseconds = 0;
	this->seed = seed ? seed : this->tck;
	srand(this->seed);
	application.init();
#ifdef HAS_WIRED_PADS
	hostPad.init();
	guestPad.init();
#endif
	this->state = SystemState::APP;
	this->paused = false;
}

void Kernal::loop() {
	uint32_t now = GETTIME();
	uint32_t delta = now - this->tck;
	this->tck = now;
	if (this->state != SystemState::OFF) {
		this->uptime.microseconds += delta;
		if (this->uptime.microseconds >= 1000000) {
			this->uptime.microseconds -= 1000000;
			this->uptime.seconds++;
		}
	}
	if (this->tck - this->refresh >= FPS_INTERVAL) {
		this->refresh = this->tck;
		// renderPixels()
	}
	if (this->state == SystemState::APP && !this->paused) {
		application.delta = delta;
		application.time += delta;
		if (application.delayTime > 0) {
			if (delta >= application.delayTime) {
				application.delayTime = 0;
			} else {
				application.delayTime -= delta;
			}
		}
		application.loop();
	}
	for (;;) {
		float microseconds = this->time % 1000000;
		float samplerate_step = floorf(microseconds / SAMPLERATE_INTERVAL);
		while (roundf(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds)
			samplerate_step++;
		uint32_t samplerate_time = roundf(samplerate_step * SAMPLERATE_INTERVAL);
		uint32_t gap = samplerate_time - microseconds;
		if (gap > this->tck - this->time)
			return;
		this->delta = gap;
		this->time += gap;
		// renderAudio()
	}
}

void Kernal::command(Command command) {
	switch (command) {
		case Command::POWER_SHORT_PRESS:
			if (this->state == SystemState::OFF) {
				this->state = SystemState::APP;
			} else if (this->state == SystemState::APP) {
				this->state = SystemState::OFF;
			}
			break;
		case Command::POWER_LONG_PRESS:
			this->init(this->seed);
			break;
		case Command::PLAY_PAUSE_PRESS:
			if (this->state == SystemState::APP) {
				this->paused = !this->paused;
			}
			break;
		case Command::MENU_LONG_PRESS:
			if (this->state == SystemState::APP) {
				application.init();
			}
			break;
		default:
			break;
	}
}

float Kernal::rnd() {
	return (float)rand() / RAND_MAX;
}
