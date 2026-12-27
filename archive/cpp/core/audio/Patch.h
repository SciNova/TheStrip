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
	float cutoff = NAN;
	float resonance = NAN;

	static Patch BASS;
	static Patch PIANO;
	static Patch SYNTH;
};

inline Patch Patch::BASS = {
	.waveform = Waveform::SINUS,
	.frequency = 110,
	.attack = 0.01,
	.decay = 0.1,
	.sustain = 0.8,
	.release = 0.2,
};

inline Patch Patch::PIANO = {
	.waveform = Waveform::SQUARE,
	.frequency = 440,
	.attack = 0.0,
	.decay = 0.3,
	.sustain = 0.3,
	.release = 0.3,
};

inline Patch Patch::SYNTH = {
	.waveform = Waveform::SAWTOOTH,
	.frequency = 440,
	.attack = 0.0,
	.decay = 0.1,
	.sustain = 0.6,
	.release = 0.15,
};
