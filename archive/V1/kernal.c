#include "kernal.h"

#include <math.h>

uint32_t GETTIME();

struct Kernal kernal;

void kernal_init() {
	kernal.tck = GETTIME();
	kernal.time = kernal.tck;
	kernal.strip_timestamp = kernal.tck;
}

void kernal_loop() {
	uint32_t now = GETTIME();
	uint32_t delta = now - kernal.tck;
	kernal.tck = now;
	kernal.uptime.microseconds += delta;
	if (kernal.uptime.microseconds >= 1000000) {
		kernal.uptime.microseconds -= 1000000;
		kernal.uptime.seconds++;
	}
	if (kernal.tck - kernal.strip_timestamp >= FPS_INTERVAL) {
		kernal.strip_timestamp = kernal.tck;
		// render_pixels()
	}
	for (;;) {
		float microseconds = kernal.time % 1000000;
		float samplerate_step = floorf(microseconds / SAMPLERATE_INTERVAL);
		while (roundf(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds)
			samplerate_step++;
		uint32_t samplerate_time = roundf(samplerate_step * SAMPLERATE_INTERVAL);
		uint32_t gap = samplerate_time - microseconds;
		if (gap > kernal.tck - kernal.time)
			return;
		kernal.delta = gap;
		kernal.time += gap;
		// audio_render()
	}
}
