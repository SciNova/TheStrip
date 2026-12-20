#include "kernal.hpp"

#include <ctime>

uint32_t GETTIME() {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint32_t)((uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000);
}

void setup() {
	kernal.init(0);
}

void loop() {
	kernal.loop();
}

int main() {
	setup();
	for (;;)
		loop();
}
