#pragma once

#include <math.h>
#include "Waveform.h"
#include "LFODestination.h"

class Sample;

struct Patch {
	Sample* sample = nullptr;
	Waveform waveform = Waveform::NONE;
	float frequency = NAN;
	float attack = NAN;
	float decay = NAN;
	float sustain = NAN;
	float release = NAN;
	float duration = NAN;
	Waveform lfoWaveform = Waveform::NONE;
	float lfoFrequency = NAN;
	LFODestination lfoDestination = LFODestination::NONE;
	float lfoAmount = NAN;
	bool lfoSync = false;
	float cutoff = NAN;
	float resonance = NAN;
};
