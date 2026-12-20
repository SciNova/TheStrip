#include "kernal.h"

extern uint32_t micros();

uint32_t GETTIME() {
	return micros();
}

void setup() {
	kernal_init(0);
}

void loop() {
	kernal_loop();
}
