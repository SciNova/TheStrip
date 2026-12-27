#include <assert.h>
#include <math.h>
#include <stdint.h>

// the tests look at the private state too
#define private public
#include "../kernal/kernal.h"
#undef private

uint32_t fake_time;

uint32_t GETTIME() {
	return fake_time;
}

void RENDER() {
}

float RANDOM() {
	return 0;
}

int main() {
	// kernal.init sets tck, time and refresh to the current time, uptime zero
	kernal = Kernal();
	fake_time = 12345;
	kernal.init();
	assert(kernal.tck == 12345);
	assert(kernal.time == 12345);
	assert(kernal.refresh == 12345);
	assert(kernal.uptime.seconds == 0 && kernal.uptime.microseconds == 0);
	assert(kernal.resolution == RESOLUTION);
	// a delta that lands uptime.microseconds at exactly 1000000 carries one full second, remainder zero
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.uptime.microseconds = 999999;
	fake_time = 1;
	kernal.loop();
	assert(kernal.uptime.seconds == 1);
	assert(kernal.uptime.microseconds == 0);
	// a delta that overshoots 1000000 carries one second and keeps the remainder
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.uptime.microseconds = 999999;
	fake_time = 2;
	kernal.loop();
	assert(kernal.uptime.seconds == 1);
	assert(kernal.uptime.microseconds == 1);
	// delta across a GETTIME wraparound is still correct, via unsigned subtraction
	kernal = Kernal();
	fake_time = UINT32_MAX - 4;
	kernal.tck = fake_time;
	kernal.time = fake_time;
	kernal.refresh = fake_time;
	kernal.state = Kernal::State::PROGRAM;
	fake_time = 10;
	kernal.loop();
	assert(kernal.tck == 10);
	assert(kernal.uptime.seconds == 0);
	assert(kernal.uptime.microseconds == 15);
	// uptime does not advance while OFF
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.state = Kernal::State::OFF;
	fake_time = 5000000;
	kernal.loop();
	assert(kernal.uptime.seconds == 0 && kernal.uptime.microseconds == 0);
	// refresh does not move before a full Kernal::FPS_INTERVAL has elapsed
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = Kernal::FPS_INTERVAL - 1;
	kernal.loop();
	assert(kernal.refresh == 0);
	// refresh moves to tck exactly once Kernal::FPS_INTERVAL has elapsed
	fake_time = ceilf(Kernal::FPS_INTERVAL);
	kernal.loop();
	assert(kernal.refresh == fake_time);
	// a jump of several FPS_INTERVALs snaps refresh straight to tck, no catch-up steps
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = Kernal::FPS_INTERVAL * 5 + 777;
	kernal.loop();
	assert(kernal.refresh == fake_time);
	// one real second of elapsed time produces exactly SAMPLERATE stops, each 22 or 23 microseconds apart
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	uint32_t previous = kernal.time;
	uint32_t stops = 0;
	for (uint32_t t = 1; t <= 1000000; t++) {
		fake_time = t;
		kernal.loop();
		if (kernal.time != previous) {
			uint32_t gap = kernal.time - previous;
			assert(gap == 22 || gap == 23);
			previous = kernal.time;
			stops++;
		}
	}
	assert(stops == SAMPLERATE);
	// a stop already found must not be found again when no further real time has elapsed
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = 30;
	kernal.loop();
	uint32_t first_stop = kernal.time;
	assert(first_stop > 0 && first_stop <= 30);
	kernal.loop();
	assert(kernal.time == first_stop);
	// the next stop found after more real time elapses is strictly after the previous one
	fake_time = 60;
	kernal.loop();
	assert(kernal.time > first_stop);
	assert(kernal.time <= 60);
	// kernal.loop never renders a stop ahead of the real elapsed time, and never hangs across a GETTIME wraparound
	kernal = Kernal();
	uint32_t near_max = UINT32_MAX - 50;
	fake_time = near_max;
	kernal.tck = near_max;
	kernal.time = near_max;
	kernal.refresh = near_max;
	fake_time = near_max + 200;
	kernal.loop();
	assert(kernal.tck == near_max + 200);
	assert(kernal.delta <= 23);
	// kernal.loop drains every due stop in one call and is left with less than one interval of headroom
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = 100000;
	kernal.loop();
	assert(kernal.time <= kernal.tck);
	assert(kernal.tck - kernal.time < 23);
	return 0;
}
