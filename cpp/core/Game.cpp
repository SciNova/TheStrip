#include "Game.h"
#include "System.h"
#include <math.h>

Game::Game(const char* name) : system(sys), audio(system.audio) {
	this->name = name;
	this->pixels = system.strip.pixels;
	this->resolution = system.strip.length;
	time = 0.0;
	levelTime = 0.0;
	level = 0;
	state = GameState::PLAY;
	delayTime = 0.0;
	for (int i = 0; i < Audio::CHANNELS; i++) {
		sounds[i] = nullptr;
	}
	audio.sounds = sounds;
}

void Game::loop() {
	float dt = system.clock.delta;
	time += dt;
	levelTime += dt;
	if (delayTime > 0.0) {
		delayTime -= dt;
		if (delayTime < 0.0) {
			delayTime = 0.0;
		}
	}
}

void Game::pause() {
	state = GameState::PAUSED;
	audio.sounds = system.sounds;
}

void Game::play() {
	state = GameState::PLAY;
	audio.sounds = sounds;
}

void Game::togglePause() {
	if (state == GameState::PLAY) {
		pause();
	} else {
		play();
	}
}

void Game::delay(float seconds) {
	delayTime = seconds;
}

void Game::clear() {
	for (int i = 0; i < resolution; i++) {
		pixels[i] = 0;
	}
}

void Game::blend(uint8_t index, uint32_t value, float alpha) {
	uint32_t a = pixels[index];
	int r = round(((a >> 16) & 0xFF) + (((value >> 16) & 0xFF) - ((a >> 16) & 0xFF)) * alpha);
	int g = round(((a >> 8) & 0xFF) + (((value >> 8) & 0xFF) - ((a >> 8) & 0xFF)) * alpha);
	int b = round((a & 0xFF) + ((value & 0xFF) - (a & 0xFF)) * alpha);
	pixels[index] = (r << 16) | (g << 8) | b;
}

void Game::setLevel(uint8_t n) {
	level = n;
}

void Game::nextLevel() {
	level += 1;
}

void Game::buildStage() {
}

void Game::playLevel() {
	buildStage();
	levelTime = 0.0;
	play();
}
