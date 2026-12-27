#pragma once

#include "Waveform.h"

class Audio;

class LFO {
public:
	Audio* audio;
	Waveform waveform;
	float frequency;
	float timestamp;

	LFO(Audio* audio, Waveform waveform = Waveform::SINUS, float frequency = 1.0);

	float render();
};
