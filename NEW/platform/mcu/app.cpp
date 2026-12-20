#include "kernal.hpp"

uint32_t micros();

uint32_t GETTIME() {
	return micros();
}

void setup() {
	kernal.init();
}

void loop() {
	kernal.loop();
}
