#include <emscripten.h>
#include <new>
#include <stdlib.h>

#include "kernal.h"
#include "input.h"
// the program is chosen by the build: -DPROGRAM=Golf includes Golf.h and runs a Golf
#define STRINGIFY2(x) #x
#define STRINGIFY(x) STRINGIFY2(x)
#include STRINGIFY(PROGRAM.h)

uint32_t GETTIME() {
	return (uint32_t)(uint64_t)(emscripten_get_now() * 1000);
}

float RANDOM() {
	return (float)rand() / RAND_MAX;
}

void SEED(uint32_t value) {
	srand(value);
}

void RENDER() {
}

void READ_BUTTONS() {
	hostPad.loop();
	guestPad.loop();
}

static PROGRAM game;

static void programLoop() {
	game.loop();
}

static void programCommand(uint8_t pad, uint8_t command) {
	game.command(pad, (Command)command);
}

static void programInit() {
	// the old game is destroyed first, so what it allocated is freed on every restart
	game.~PROGRAM();
	program = new (&game) PROGRAM();
	program->create = programInit;
	program->loop = programLoop;
	program->command = programCommand;
	program->pixels = kernal.pixels;
}

void setup() {
	programInit();
	kernal.init();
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

// called by the page before main(), so the program starts at this resolution
EMSCRIPTEN_KEEPALIVE
void set_resolution(uint32_t resolution) {
	if (resolution >= 1 && resolution <= RESOLUTION)
		kernal.resolution = resolution;
}

EMSCRIPTEN_KEEPALIVE
void set_host_pins(uint32_t pins) {
	hostPad.pinsIn = pins;
}

EMSCRIPTEN_KEEPALIVE
void set_guest_pins(uint32_t pins) {
	guestPad.pinsIn = pins;
}

}
