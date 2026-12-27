#include "Audio.h"
#include "Sound.h"
#include "Patch.h"
#include <math.h>

Audio::Audio() {
	sampleRate = 48000;
	timestamp = 0.0;
	for (int i = 0; i < CHANNELS; i++) {
		channels[i] = 0.0;
	}
}

void Audio::play(Patch* sound) {
	playCustom(sound->frequency, sound->waveform, sound->duration,
		sound->attack, sound->decay, sound->sustain, sound->release,
		sound->cutoff, sound->resonance,
		sound->lfoWaveform, sound->lfoFrequency, sound->lfoAmount, sound->lfoDestination);
}

void Audio::playNote(int note, Waveform waveform, float duration,
		float attack, float decay, float sustain, float release,
		float cutoff, float resonance,
		Waveform lfoWaveform, float lfoFrequency, float lfoAmount,
		LFODestination lfoDestination, int channel) {
	Sound* sound = new Sound(this);
	sound->playNote(note, waveform, duration, attack, decay, sustain, release,
		cutoff, resonance, lfoWaveform, lfoFrequency, lfoAmount, lfoDestination);
	sounds[channel != -1 ? channel : freeChannel()] = sound;
}

void Audio::playCustom(float frequency, Waveform waveform, float duration,
		float attack, float decay, float sustain, float release,
		float cutoff, float resonance,
		Waveform lfoWaveform, float lfoFrequency, float lfoAmount,
		LFODestination lfoDestination, int channel) {
	Sound* sound = new Sound(this);
	sound->playCustom(frequency, waveform, duration, attack, decay, sustain, release,
		cutoff, resonance, lfoWaveform, lfoFrequency, lfoAmount, lfoDestination);
	sounds[channel != -1 ? channel : freeChannel()] = sound;
}

void Audio::playSample(Sample* sample, int note, float rate, bool loop, float duration, float volume,
		Waveform lfoWaveform, float lfoFrequency, LFODestination lfoDestination,
		float lfoAmount, float cutoff, float resonance, float offset, int channel) {
	Sound* sound = new Sound(this);
	sound->playSample(sample, note, rate, loop, duration, volume, lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance, offset);
	sounds[channel != -1 ? channel : freeChannel()] = sound;
}

int Audio::freeChannel() {
	int index = -1;
	for (int i = 0; i < CHANNELS; i++) {
		if (!sounds[i]) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		index = 0;
		for (int i = 1; i < CHANNELS; i++) {
			if (sounds[i]->timestamp < sounds[index]->timestamp) {
				index = i;
			}
		}
	}
	return index;
}

void Audio::loop() {
}

float Audio::render() {
	for (int i = 0; i < CHANNELS; i++) {
		channels[i] = sounds[i] ? sounds[i]->render() : 0.0;
	}

	float sum = 0.0;
	for (int i = 0; i < CHANNELS; i++) {
		sum += channels[i];
	}

	timestamp += 1 / sampleRate;
	return sum;
}

void Audio::noteOff(int channel) {
	if (channel != -1) {
		if (sounds[channel]) {
			sounds[channel]->noteOff();
		}
		return;
	}
	for (int i = 0; i < CHANNELS; i++) {
		if (sounds[i]) {
			sounds[i]->noteOff();
		}
	}
}

void Audio::stop() {
	for (int i = 0; i < CHANNELS; i++) {
		if (sounds[i]) {
			sounds[i]->stop();
		}
	}
}
