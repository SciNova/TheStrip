#pragma once

#include <math.h>
#include "Note.h"
#include "Waveform.h"
#include "LFODestination.h"
#include "LFO.h"
#include "Filter.h"

class Audio;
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

	void playNote(int note, Waveform waveform, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			float cutoff = NAN, float resonance = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, float lfoAmount = NAN,
			LFODestination lfoDestination = LFODestination::NONE);

	void playCustom(float frequency, Waveform waveform, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			float cutoff = NAN, float resonance = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, float lfoAmount = NAN,
			LFODestination lfoDestination = LFODestination::NONE);

	void playSample(Sample* sample, int note = Note::NONE, float rate = NAN, bool loop = false, float duration = NAN, float volume = 1.0,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::VOLUME,
			float lfoAmount = 1.0, float cutoff = NAN, float resonance = NAN, float offset = NAN);

	void applyLfoAndFilter(float cutoff, float resonance,
			Waveform lfoWaveform, float lfoFrequency, float lfoAmount, LFODestination lfoDestination);

	void noteOff();
	void remove();
	void stop();
	float render();
	float renderSynth();
	float renderSample();
};
