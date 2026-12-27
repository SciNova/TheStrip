extern "C" {
#include "kernal.h"
}

extern "C" uint32_t GETTIME() {
	return micros();
}

void setup() {
	kernal_init();
}

void loop() {
	kernal_loop();
}
