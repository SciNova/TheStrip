#include "Audio.h"
#include "Sound.h"
#include "Patch.h"
#include "../System.h"
#include "../Game.h"
#include <math.h>

Audio::Audio(System& system) : system(system), lfo(this) {
	sampleRate = 48000;
	timestamp = 0.0;
	for (int i = 0; i < CHANNELS; i++) {
		channels[i] = 0.0;
	}
}

void Audio::playSynth(Patch* patch, float frequency) {
	playSynthCustom(Waveform::NONE, !isnan(frequency) ? frequency : patch->frequency,
		NAN, NAN, NAN, NAN, NAN, Waveform::NONE, NAN, LFODestination::NONE, NAN, false, NAN, NAN, patch);
}

void Audio::playSynthCustom(Waveform waveform, float frequency, float duration,
		float attack, float decay, float sustain, float release,
		Waveform lfoWaveform, float lfoFrequency, LFODestination lfoDestination,
		float lfoAmount, bool lfoSync, float cutoff, float resonance,
		Patch* patch, float offset, int channel) {
	Sound* sound = new Sound(this);
	sound->playSynth(waveform, frequency, duration, attack, decay, sustain, release,
		lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, lfoSync, cutoff, resonance, patch, offset);
	soundsOf(system)[channel != -1 ? channel : freeChannel()] = sound;
}

void Audio::playSample(Sample* sample, int note, float rate, bool loop, float duration, float volume,
		Waveform lfoWaveform, float lfoFrequency, LFODestination lfoDestination,
		float lfoAmount, bool lfoSync, float cutoff, float resonance, float offset, int channel) {
	Sound* sound = new Sound(this);
	sound->playSample(sample, note, rate, loop, duration, volume, lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, lfoSync, cutoff, resonance, offset);
	soundsOf(system)[channel != -1 ? channel : freeChannel()] = sound;
}

int Audio::freeChannel() {
	Sound** sounds = soundsOf(system);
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
	Sound** sounds = soundsOf(system);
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
	Sound** sounds = soundsOf(system);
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
	Sound** sounds = soundsOf(system);
	for (int i = 0; i < CHANNELS; i++) {
		if (sounds[i]) {
			sounds[i]->stop();
		}
	}
}

Sound** Audio::soundsOf(System& system) {
	return system.game ? system.game->sounds : system.sounds;
}
