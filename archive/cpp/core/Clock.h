#pragma once

#if defined(ARDUINO)
#include <Arduino.h>
#else
#include <time.h>
#endif

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif

class Clock {
public:
	double time = 0;
	double delta = 0;

	inline void update() {
		double n;
#if defined(__EMSCRIPTEN__)
		n = emscripten_get_now() / 1000.0;
#elif defined(ARDUINO)
		n = micros() / 1000000.0;
#else
		struct timespec ts;
		clock_gettime(CLOCK_MONOTONIC, &ts);
		n = ts.tv_sec + ts.tv_nsec / 1e9;
#endif

		delta = time == 0.0 ? 0.0 : n - time;
		time = n;
	}
};
