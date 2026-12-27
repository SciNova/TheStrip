#pragma once

#if defined(ARDUINO)
#include <Arduino.h>
#else
#include <time.h>
#endif

class RTC {
public:
	long date = 0;
	double time = 0;

	inline void update() {
#if defined(ARDUINO)
		double elapsed = micros() / 1000000.0;
		date = (long)(elapsed / 86400.0);
		time = elapsed - date * 86400.0;
#else
		struct timespec ts;
		clock_gettime(CLOCK_REALTIME, &ts);
		date = ts.tv_sec / 86400;
		time = (ts.tv_sec % 86400) + ts.tv_nsec / 1e9;
#endif
	}
};
