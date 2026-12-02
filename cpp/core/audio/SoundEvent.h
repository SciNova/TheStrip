#pragma once

#include <math.h>
#include "Patch.h"

class Sample;

class SoundEvent {
public:
	Patch* sound;
	int note;
	int position;
	float duration;
	float volume;
	float offset;
	float samplePosition;

	SoundEvent(Patch* sound, int note, int position, float duration, float volume = 1.0, float offset = NAN);

	float render();
	float renderSynth();
	float renderSample();
};
