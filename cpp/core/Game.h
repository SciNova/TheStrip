#pragma once

#include <stdint.h>
#include "audio/Audio.h"

class System;
class Sound;

enum class GameState {
	PLAY,
	PAUSED,
	COMPLETED,
};

class Game {
public:
	System& system;
	Audio& audio;
	uint32_t* pixels;
	uint8_t resolution;
	const char* name;
	float time;
	float levelTime;
	uint8_t level;
	GameState state;
	float delayTime;
	Sound* sounds[Audio::CHANNELS];

	Game(const char* name);
	virtual ~Game() {}

	virtual void loop();
	void pause();
	void play();
	void togglePause();
	void delay(float seconds);
	void clear();
	void blend(uint8_t index, uint32_t value, float alpha);
	void setLevel(uint8_t n);
	void nextLevel();
	virtual void buildStage();
	void playLevel();
};
