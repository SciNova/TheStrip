#include "kernal.h"

#include <time.h>

uint32_t GETTIME() {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint32_t)((uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000);
}

int main() {
	kernal_init();
	for (;;)
		kernal_loop();
}
