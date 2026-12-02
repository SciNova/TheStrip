#pragma once

#include <math.h>
#include "LFO.h"
#include "Waveform.h"
#include "LFODestination.h"
#include "Note.h"

class System;
class Game;
class Sound;
class Patch;
class Sample;

class Audio {
public:
	static constexpr int CHANNELS = 10;

	System& system;
	float sampleRate;
	float timestamp;
	float channels[CHANNELS];
	LFO lfo;

	Audio(System& system);

	void playSynth(Patch* patch, float frequency = NAN);

	void playSynthCustom(Waveform waveform, float frequency, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::NONE,
			float lfoAmount = NAN, bool lfoSync = false, float cutoff = NAN, float resonance = NAN,
			Patch* patch = nullptr, float offset = NAN, int channel = -1);

	void playSample(Sample* sample, int note = Note::NONE, float rate = NAN, bool loop = false, float duration = NAN, float volume = 1.0,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::VOLUME,
			float lfoAmount = 1.0, bool lfoSync = false, float cutoff = NAN, float resonance = NAN, float offset = NAN, int channel = -1);

	int freeChannel();
	void loop();
	float render();
	void noteOff(int channel = -1);
	void stop();

private:
	Sound** soundsOf(System& system);
};
