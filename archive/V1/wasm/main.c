#include "kernal.h"

#include <emscripten.h>

uint32_t GETTIME() {
	return (uint32_t)(uint64_t)(emscripten_get_now() * 1000);
}

static void frame() {
	kernal_loop();
}

int main() {
	kernal_init();
	emscripten_set_main_loop(frame, 0, 1);
	return 0;
}
