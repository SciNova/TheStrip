#ifndef LIBRARY_H
#define LIBRARY_H

#include "audio.h"

#include "CROWD_CHEERING.h"
#include "CROWD_BOOING.h"

struct Library {
	AudioClip sounds[2];
};

struct Library library = {
	.sounds = {
		{ sizeof(CROWD_CHEERING) / sizeof(AudioFrame), CROWD_CHEERING },
		{ sizeof(CROWD_BOOING) / sizeof(AudioFrame), CROWD_BOOING },
	},
};

#endif
