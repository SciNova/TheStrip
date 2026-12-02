#pragma once

#include <math.h>
#include "Note.h"
#include "Waveform.h"
#include "LFODestination.h"
#include "LFO.h"
#include "Filter.h"

class Audio;
class System;
class Patch;
class Sample;

class Sound {
public:
	Audio* audio;
	bool playing;

	float timestamp;
	float duration;
	float volume;
	LFO lfo;
	LFODestination lfoDestination;
	float lfoAmount;
	bool lfoSync;
	Filter filter;

	Waveform waveform;
	float frequency;
	float attack;
	float decay;
	float sustain;
	float release;
	float phase;
	float releaseTimestamp;
	float releaseVolume;

	Sample* sample;
	float rate;
	bool loop;
	float position;

	Sound(Audio* audio);

	void playSynth(Waveform waveform, float frequency, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::NONE,
			float lfoAmount = NAN, bool lfoSync = false, float cutoff = NAN, float resonance = NAN,
			Patch* patch = nullptr, float offset = NAN);

	void playSample(Sample* sample, int note = Note::NONE, float rate = NAN, bool loop = false, float duration = NAN, float volume = 1.0,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::VOLUME,
			float lfoAmount = 1.0, bool lfoSync = false, float cutoff = NAN, float resonance = NAN, float offset = NAN);

	void applyLfoAndFilter(Waveform lfoWaveform, float lfoFrequency, LFODestination lfoDestination,
			float lfoAmount, bool lfoSync, float cutoff, float resonance, Patch* patch);

	void noteOff();
	void remove();
	void stop();
	float render();
	float renderSynth();
	float renderSample();
};
