#pragma once

#include "Patch.h"
#include "Waveform.h"
#include "LFODestination.h"

class Sample;

class SystemSample {
public:
	static Sample* BOOING;
	static Sample* CHEERING;
};

inline Sample* SystemSample::BOOING = nullptr;
inline Sample* SystemSample::CHEERING = nullptr;

class SystemSound {
public:
	static Patch TICK;
	static Patch SHOOT;
	static Patch WARNING;
	static Patch EXPLOSION;
	static Patch SPAWN;
	static Patch CHECKPOINT;
};

inline Patch SystemSound::TICK = {
	.waveform = Waveform::NOISE,
	.frequency = 7000,
	.attack = 0.0,
	.decay = 0.01,
	.sustain = 0.0,
	.release = 0.0,
	.duration = 0.015,
};

inline Patch SystemSound::SHOOT = {
	.waveform = Waveform::SAWTOOTH,
	.frequency = 1200,
	.attack = 0.0,
	.decay = 0.05,
	.sustain = 0.3,
	.release = 0.03,
	.duration = 0.07,
	.lfoWaveform = Waveform::REVERSE_SAWTOOTH,
	.lfoFrequency = 6,
	.lfoDestination = LFODestination::PITCH,
	.lfoAmount = 0.9,
};

inline Patch SystemSound::WARNING = {
	.waveform = Waveform::SQUARE,
	.frequency = 150,
	.attack = 0.0,
	.decay = 0.05,
	.sustain = 0.8,
	.release = 0.05,
	.duration = 0.4,
	.lfoWaveform = Waveform::SQUARE,
	.lfoFrequency = 30,
	.lfoDestination = LFODestination::VOLUME,
	.lfoAmount = 0.8,
};

inline Patch SystemSound::EXPLOSION = {
	.waveform = Waveform::NOISE,
	.frequency = 1200,
	.attack = 0.0,
	.decay = 0.7,
	.sustain = 0.0,
	.release = 0.15,
	.duration = 0.9,
	.lfoWaveform = Waveform::REVERSE_SAWTOOTH,
	.lfoFrequency = 1.2,
	.lfoDestination = LFODestination::CUTOFF,
	.lfoAmount = 0.9,
	.cutoff = 3000,
	.resonance = 0.3,
};

inline Patch SystemSound::SPAWN = {
	.waveform = Waveform::SINUS,
	.frequency = 1800,
	.attack = 0.0,
	.decay = 0.06,
	.sustain = 0.0,
	.release = 0.02,
	.duration = 0.08,
	.lfoWaveform = Waveform::SAWTOOTH,
	.lfoFrequency = 8,
	.lfoDestination = LFODestination::PITCH,
	.lfoAmount = 0.7,
};

inline Patch SystemSound::CHECKPOINT = {
	.waveform = Waveform::SINUS,
	.frequency = 1700,
	.attack = 0.0,
	.decay = 0.3,
	.sustain = 0.0,
	.release = 0.02,
	.duration = 0.3,
};
