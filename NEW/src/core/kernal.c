#include "kernal.h"

#include "application.h"
#include "command.h"
#include "input.h"

#include <math.h>

uint32_t GETTIME();

struct Kernal kernal;

void kernal_init() {
	kernal.tck_ = GETTIME();
	kernal.time = kernal.tck_;
	kernal.refresh_ = kernal.tck_;
	kernal.resolution = RESOLUTION;
	kernal.uptime.seconds = 0;
	kernal.uptime.microseconds = 0;
	application_init();
#ifdef HAS_WIRED_PADS
	pad_init(&hostPad);
	pad_init(&guestPad);
#endif
	kernal.state = SYSTEM_STATE_APP;
	kernal.paused = false;
}

void kernal_loop() {
	uint32_t now = GETTIME();
	uint32_t delta = now - kernal.tck_;
	kernal.tck_ = now;
	if (kernal.state != SYSTEM_STATE_OFF) {
		kernal.uptime.microseconds += delta;
		if (kernal.uptime.microseconds >= 1000000) {
			kernal.uptime.microseconds -= 1000000;
			kernal.uptime.seconds++;
		}
	}
	if (kernal.tck_ - kernal.refresh_ >= FPS_INTERVAL) {
		kernal.refresh_ = kernal.tck_;
		// render_pixels()
	}
	if (kernal.state == SYSTEM_STATE_APP && !kernal.paused) {
		application.delta = delta;
		application.time += delta;
		if (application.delayTime > 0) {
			if (delta >= application.delayTime) {
				application.delayTime = 0;
			} else {
				application.delayTime -= delta;
			}
		}
		application_loop();
	}
	for (;;) {
		float microseconds = kernal.time % 1000000;
		float samplerate_step = floorf(microseconds / SAMPLERATE_INTERVAL);
		while (roundf(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds)
			samplerate_step++;
		uint32_t samplerate_time = roundf(samplerate_step * SAMPLERATE_INTERVAL);
		uint32_t gap = samplerate_time - microseconds;
		if (gap > kernal.tck_ - kernal.time)
			return;
		kernal.delta = gap;
		kernal.time += gap;
		// audio_render()
	}
}

void kernal_command(uint8_t command) {
	switch (command) {
		case COMMAND_POWER_RELEASE:
			if (kernal.state == SYSTEM_STATE_OFF) {
				kernal.state = SYSTEM_STATE_APP;
			} else if (kernal.state == SYSTEM_STATE_APP) {
				kernal.state = SYSTEM_STATE_OFF;
			}
			break;
		case COMMAND_POWER_HOLD:
			kernal_init();
			break;
		case COMMAND_PAUSE_PRESS:
			if (kernal.state == SYSTEM_STATE_APP) {
				kernal.paused = !kernal.paused;
			}
			break;
		case COMMAND_MENU_HOLD:
			if (kernal.state == SYSTEM_STATE_APP) {
				application_init();
			}
			break;
	}
}
