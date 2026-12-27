#include "../kernal.h"

#include <assert.h>
#include <stdint.h>

uint32_t fake_time;

uint32_t GETTIME() {
	return fake_time;
}

int main() {
	// kernal_init sets tck, time and strip_timestamp to the current time, uptime zero
	kernal = (struct Kernal){0};
	fake_time = 12345;
	kernal_init();
	assert(kernal.tck == 12345);
	assert(kernal.time == 12345);
	assert(kernal.strip_timestamp == 12345);
	assert(kernal.uptime.seconds == 0 && kernal.uptime.microseconds == 0);

	// a delta that lands uptime.microseconds at exactly 1000000 carries one full second, remainder zero
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	kernal.uptime.microseconds = 999999;
	fake_time = 1;
	kernal_loop();
	assert(kernal.uptime.seconds == 1);
	assert(kernal.uptime.microseconds == 0);

	// a delta that overshoots 1000000 carries one second and keeps the remainder
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	kernal.uptime.microseconds = 999999;
	fake_time = 2;
	kernal_loop();
	assert(kernal.uptime.seconds == 1);
	assert(kernal.uptime.microseconds == 1);

	// delta across a GETTIME wraparound is still correct, via unsigned subtraction
	kernal = (struct Kernal){0};
	fake_time = UINT32_MAX - 4;
	kernal.tck = fake_time;
	kernal.time = fake_time;
	kernal.strip_timestamp = fake_time;
	fake_time = 10;
	kernal_loop();
	assert(kernal.tck == 10);
	assert(kernal.uptime.seconds == 0);
	assert(kernal.uptime.microseconds == 15);

	// strip_timestamp does not move before a full FPS_INTERVAL has elapsed
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	fake_time = FPS_INTERVAL - 1;
	kernal_loop();
	assert(kernal.strip_timestamp == 0);

	// strip_timestamp moves to tck exactly once FPS_INTERVAL has elapsed
	fake_time = FPS_INTERVAL;
	kernal_loop();
	assert(kernal.strip_timestamp == FPS_INTERVAL);

	// a jump of several FPS_INTERVALs snaps strip_timestamp straight to tck, no catch-up steps
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	fake_time = FPS_INTERVAL * 5 + 777;
	kernal_loop();
	assert(kernal.strip_timestamp == fake_time);

	// one real second of elapsed time produces exactly SAMPLERATE stops, each 22 or 23 microseconds apart
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	uint32_t previous = kernal.time;
	uint32_t stops = 0;
	for (uint32_t t = 1; t <= 1000000; t++) {
		fake_time = t;
		kernal_loop();
		if (kernal.time != previous) {
			uint32_t gap = kernal.time - previous;
			assert(gap == 22 || gap == 23);
			previous = kernal.time;
			stops++;
		}
	}
	assert(stops == SAMPLERATE);

	// a stop already found must not be found again when no further real time has elapsed
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	fake_time = 30;
	kernal_loop();
	uint32_t first_stop = kernal.time;
	assert(first_stop > 0 && first_stop <= 30);
	kernal_loop();
	assert(kernal.time == first_stop);

	// the next stop found after more real time elapses is strictly after the previous one
	fake_time = 60;
	kernal_loop();
	assert(kernal.time > first_stop);
	assert(kernal.time <= 60);

	// kernal_loop never renders a stop ahead of the real elapsed time, and never hangs across a GETTIME wraparound
	kernal = (struct Kernal){0};
	uint32_t near_max = UINT32_MAX - 50;
	fake_time = near_max;
	kernal.tck = near_max;
	kernal.time = near_max;
	kernal.strip_timestamp = near_max;
	fake_time = near_max + 200;
	kernal_loop();
	assert(kernal.tck == near_max + 200);
	assert(kernal.delta <= 23);

	// kernal_loop drains every due stop in one call and is left with less than one interval of headroom
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init();
	fake_time = 100000;
	kernal_loop();
	assert(kernal.time <= kernal.tck);
	assert(kernal.tck - kernal.time < 23);

	return 0;
}
