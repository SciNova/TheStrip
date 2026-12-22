#include <emscripten.h>
#include <math.h>
#include <stdlib.h>

#include "kernal.h"
#include "input.h"
#include "MoodLight.h"

uint32_t GETTIME() {
	return (uint32_t)(uint64_t)(emscripten_get_now() * 1000);
}

float RANDOM() {
	return (float)rand() / RAND_MAX;
}

void SEED(uint32_t value) {
	srand(value);
}

float MIN(float x, float y) {
	return x < y ? x : y;
}

float MAX(float x, float y) {
	return x > y ? x : y;
}

float ABS(float x) {
	return fabsf(x);
}

float ROUND(float x) {
	return roundf(x);
}

void RENDER() {
}

void READ_BUTTONS() {
	pad_loop(&host_pad);
	pad_loop(&guest_pad);
}

static App *game = nullptr;

static void appInit() {
	game = new MoodLight();
	game->pixels = kernal.pixels;
}

static void appLoop() {
	game->time = application.time;
	game->delta = application.delta;
	game->loop();
}

static void appCommand(uint8_t command) {
	game->command((Command)command);
}

void setup() {
	application.init = appInit;
	application.loop = appLoop;
	application.command = appCommand;
	kernal_init();
}

void loop() {
	kernal_loop();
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

EMSCRIPTEN_KEEPALIVE
void set_host_pins(uint32_t pins) {
	host_pad.pins_in = pins;
}

EMSCRIPTEN_KEEPALIVE
void set_guest_pins(uint32_t pins) {
	guest_pad.pins_in = pins;
}

}
