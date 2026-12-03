#pragma once

#include <math.h>
#include "Waveform.h"
#include "LFODestination.h"
#include "Note.h"

class Sound;
class Patch;
class Sample;

class Audio {
public:
	static constexpr int CHANNELS = 10;

	Sound** sounds = nullptr;
	float sampleRate;
	float timestamp;
	float channels[CHANNELS];

	Audio();

	void play(Patch* sound);

	void playNote(int note, Waveform waveform, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			float cutoff = NAN, float resonance = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, float lfoAmount = NAN,
			LFODestination lfoDestination = LFODestination::NONE, int channel = -1);

	void playCustom(float frequency, Waveform waveform, float duration = NAN,
			float attack = NAN, float decay = NAN, float sustain = NAN, float release = NAN,
			float cutoff = NAN, float resonance = NAN,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, float lfoAmount = NAN,
			LFODestination lfoDestination = LFODestination::NONE, int channel = -1);

	void playSample(Sample* sample, int note = Note::NONE, float rate = NAN, bool loop = false, float duration = NAN, float volume = 1.0,
			Waveform lfoWaveform = Waveform::NONE, float lfoFrequency = NAN, LFODestination lfoDestination = LFODestination::VOLUME,
			float lfoAmount = 1.0, float cutoff = NAN, float resonance = NAN, float offset = NAN, int channel = -1);

	int freeChannel();
	void loop();
	float render();
	void noteOff(int channel = -1);
	void stop();
};
