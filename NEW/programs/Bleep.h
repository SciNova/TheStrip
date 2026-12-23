#ifndef BLEEP_H
#define BLEEP_H

#include <stdint.h>

#include "../kernal/adsr.h"
#include "../kernal/vco.h"

enum class LFODestination {
	PITCH,
	VOLUME,
	CUTOFF,
};

class Filter {
public:
	float cutoff = 0; // 0 = no filter
	float resonance = 0;
};

class LFO {
public:
	WaveformType waveform = WaveformType::NONE;
	float frequency = 0;
	LFODestination destination = LFODestination::PITCH;
	float amount = 0;
};

class Bleep {
public:
	WaveformType waveform = WaveformType::NONE;
	float frequency = 0;
	float volume = 0;
	Envelope envelope;
	Filter filter;
	LFO lfo;
};

#endif
