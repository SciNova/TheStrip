#include <math.h>
#include <new>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#include "kernal.h"
#include "MoodLight.h"

uint32_t GETTIME() {
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return (uint32_t)(tv.tv_sec * 1000000 + tv.tv_usec);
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
	printf("\r");
	for (uint32_t i = 0; i < kernal.resolution; i++) {
		uint32_t color = kernal.pixels[i];
		uint8_t r = (color >> 16) & 0xFF;
		uint8_t g = (color >> 8) & 0xFF;
		uint8_t b = color & 0xFF;
		printf("\033[48;2;%d;%d;%dm \033[0m", r, g, b);
	}
	fflush(stdout);
}

static MoodLight game;

static void programLoop() {
	game.loop();
}

static void programInit() {
	program = new (&game) MoodLight();
	program->create = programInit;
	program->loop = programLoop;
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
	for (;;) {
		loop();
	}
}
