#include "kernal.h"

extern uint32_t micros();

uint32_t GETTIME() {
	return micros();
}

void setup() {
	kernal_init();
}

void loop() {
	kernal_loop();
}
