#pragma once

#include <stdint.h>
#include "audio/Audio.h"
#include "Strip.h"
#include "Clock.h"

class Game;
class Sound;

class System {
public:
	Game* game;
	Audio* audio;
	Strip strip;
	Clock clock;
	Sound* sounds[Audio::CHANNELS];

	System(uint8_t resolution = 120);
};

extern System sys;
