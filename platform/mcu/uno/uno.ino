#include <Arduino.h>
#undef min
#undef max
#undef abs
#undef round
#include <new>

#include "kernal.h"
#include "input.h"
#include "MoodLight.h"

extern "C" {
uint32_t micros();
}

long random(long max);
void randomSeed(uint32_t seed);

uint32_t GETTIME() {
	return micros();
}

float RANDOM() {
	return (float)random(1000000) / 1000000.0f;
}

void SEED(uint32_t value) {
	randomSeed(value);
}

void RENDER() {
}

void READ_BUTTONS() {
}

static MoodLight game;

static void programLoop() {
	game.loop();
}

static void programCommand(uint8_t pad, uint8_t command) {
	game.command(pad, (Command)command);
}

static void programInit() {
	// the old game is destroyed first, so what it allocated is freed on every restart
	game.~MoodLight();
	program = new (&game) MoodLight();
	program->create = programInit;
	program->loop = programLoop;
	program->command = programCommand;
	program->pixels = kernal.pixels;
}

extern "C" {

void setup() {
	programInit();
	kernal.init();
}

void loop() {
	kernal.loop();
}

}
