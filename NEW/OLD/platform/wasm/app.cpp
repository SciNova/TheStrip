#include "kernal.hpp"

#include <emscripten.h>

uint32_t GETTIME() {
	return (uint32_t)(uint64_t)(emscripten_get_now() * 1000);
}

void setup() {
	kernal.init(0);
}

void loop() {
	kernal.loop();
}

int main() {
	setup();
	emscripten_set_main_loop(loop, 0, 1);
	return 0;
}

extern "C" {

EMSCRIPTEN_KEEPALIVE
uint8_t *get_pixels() {
	return (uint8_t *)kernal.pixels;
}

EMSCRIPTEN_KEEPALIVE
uint32_t get_resolution() {
	return kernal.resolution;
}

}
