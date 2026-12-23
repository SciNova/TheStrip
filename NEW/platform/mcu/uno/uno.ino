#include <Arduino.h>
#include <math.h>
#include <new>

#include "c/kernal.h"
#include "c/input.h"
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
}

static MoodLight game;

static void programLoop() {
	game.loop();
}

static void programCommand(uint8_t command) {
	game.command((Command)command);
}

static void programInit() {
	program = new (&game) MoodLight();
	program->create = programInit;
	program->loop = programLoop;
	program->command = programCommand;
	program->pixels = kernal.pixels;
}

extern "C" {

void setup() {
	programInit();
	kernal_init();
}

void loop() {
	kernal_loop();
}

}
