#include "sys.h"

#include <math.h>

#ifdef ARDUINO
#include <Arduino.h>

uint32_t GETTIME() {
	return micros();
}
#else
#include <time.h>

uint32_t GETTIME() {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint32_t)((uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000);
}
#endif

struct Sys sys;

void sys_init() {
	sys.timestamp = GETTIME();
}

uint32_t sys_next(Clock time) {
	uint64_t audio_stop = (uint64_t)time.seconds * SAMPLERATE
		+ (uint64_t)floor((double)time.microseconds * SAMPLERATE / 1000000) + 1;
	uint32_t audio_seconds = audio_stop / SAMPLERATE;
	uint32_t audio_microseconds = (uint32_t)ceil((double)(audio_stop % SAMPLERATE) * 1000000 / SAMPLERATE);
	uint32_t audio_offset = (audio_seconds - time.seconds) * 1000000 + audio_microseconds - time.microseconds;

	uint64_t strip_stop = (uint64_t)time.seconds * FPS
		+ (uint64_t)floor((double)time.microseconds * FPS / 1000000) + 1;
	uint32_t strip_seconds = strip_stop / FPS;
	uint32_t strip_microseconds = (uint32_t)ceil((double)(strip_stop % FPS) * 1000000 / FPS);
	uint32_t strip_offset = (strip_seconds - time.seconds) * 1000000 + strip_microseconds - time.microseconds;

	if (strip_offset < audio_offset) {
		return strip_offset;
	}
	return audio_offset;
}

void sys_tick() {
	uint32_t now = GETTIME();
	sys.tick.delta = now - sys.timestamp;
	sys.timestamp = now;

	Clock stop = sys.tick;
	uint32_t offset = 0;
	for (;;) {
		uint32_t gap = sys_next(stop);
		offset += gap;
		if (offset > sys.tick.delta) {
			break;
		}
		stop.microseconds += gap;
		if (stop.microseconds >= 1000000) {
			stop.microseconds -= 1000000;
			stop.seconds++;
		}
		sys.time.delta = (stop.seconds - sys.time.seconds) * 1000000 + stop.microseconds - sys.time.microseconds;
		sys.time.seconds = stop.seconds;
		sys.time.microseconds = stop.microseconds;
		sys_loop();
	}

	sys.tick.microseconds += sys.tick.delta;
	if (sys.tick.microseconds >= 1000000) {
		sys.tick.microseconds -= 1000000;
		sys.tick.seconds++;
	}
}

void sys_loop() {
}
