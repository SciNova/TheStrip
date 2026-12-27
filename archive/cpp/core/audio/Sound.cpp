#include "Sound.h"
#include "Audio.h"
#include "Sample.h"
#include <math.h>

Sound::Sound(Audio* audio) : lfo(audio), filter(audio) {
	this->audio = audio;
	playing = false;

	timestamp = 0.0;
	duration = NAN;
	volume = 0.0;
	lfoDestination = LFODestination::NONE;
	lfoAmount = NAN;

	waveform = Waveform::NONE;
	frequency = 0.0;
	attack = NAN;
	decay = NAN;
	sustain = NAN;
	release = NAN;
	phase = 0.0;
	releaseTimestamp = NAN;
	releaseVolume = 0.0;

	sample = nullptr;
	rate = 1.0;
	loop = false;
	position = 0.0;
}

void Sound::playNote(int note, Waveform waveform, float duration,
		float attack, float decay, float sustain, float release,
		float cutoff, float resonance,
		Waveform lfoWaveform, float lfoFrequency, float lfoAmount,
		LFODestination lfoDestination) {
	playCustom(Note::frequency(note), waveform, duration, attack, decay, sustain, release,
		cutoff, resonance, lfoWaveform, lfoFrequency, lfoAmount, lfoDestination);
}

void Sound::playCustom(float frequency, Waveform waveform, float duration,
		float attack, float decay, float sustain, float release,
		float cutoff, float resonance,
		Waveform lfoWaveform, float lfoFrequency, float lfoAmount,
		LFODestination lfoDestination) {
	this->waveform = waveform;
	this->frequency = frequency;
	this->attack = !isnan(attack) ? attack : 0.0;
	this->decay = !isnan(decay) ? decay : 0.0;
	this->sustain = !isnan(sustain) ? sustain : 1.0;
	this->release = !isnan(release) ? release : 0.0;
	this->duration = duration;
	timestamp = audio->timestamp;
	phase = 0.0;
	playing = true;
	volume = 0.0;
	releaseTimestamp = NAN;
	releaseVolume = 0.0;

	applyLfoAndFilter(cutoff, resonance, lfoWaveform, lfoFrequency, lfoAmount, lfoDestination);
}

void Sound::playSample(Sample* sample, int note, float rate, bool loop, float duration, float volume,
		Waveform lfoWaveform, float lfoFrequency, LFODestination lfoDestination,
		float lfoAmount, float cutoff, float resonance, float offset) {
	this->sample = sample;
	if (!isnan(rate)) {
		this->rate = rate;
	} else if (note != Note::NONE) {
		this->rate = Note::frequency(note) / Note::frequency(Note::C2);
	}
	this->loop = loop;
	this->volume = volume;

	int naturalLength = sample->length;
	float naturalDuration = naturalLength > 0 ? (naturalLength / this->rate) / audio->sampleRate : 0.0;
	this->duration = !isnan(duration) ? duration : naturalDuration;

	timestamp = audio->timestamp;
	position = !isnan(offset) ? offset * audio->sampleRate : 0.0;
	playing = true;

	applyLfoAndFilter(cutoff, resonance, lfoWaveform, lfoFrequency, lfoAmount, lfoDestination);
}

void Sound::applyLfoAndFilter(float cutoff, float resonance,
		Waveform lfoWaveform, float lfoFrequency, float lfoAmount, LFODestination lfoDestination) {
	if (lfoWaveform != Waveform::NONE) {
		lfo.waveform = lfoWaveform;
	}
	if (!isnan(lfoFrequency)) {
		lfo.frequency = lfoFrequency;
	}
	this->lfoDestination = lfoDestination;
	this->lfoAmount = !isnan(lfoAmount) ? lfoAmount : 1.0;

	if (!isnan(cutoff)) {
		filter.cutoff = cutoff;
	}
	if (!isnan(resonance)) {
		filter.resonance = resonance;
	}
}

void Sound::noteOff() {
	if (!playing) {
		return;
	}
	playing = false;
	releaseTimestamp = audio->timestamp;
	releaseVolume = volume;
}

void Sound::remove() {
	for (int i = 0; i < Audio::CHANNELS; i++) {
		if (audio->sounds[i] == this) {
			audio->sounds[i] = nullptr;
			break;
		}
	}
}

void Sound::stop() {
	playing = false;
	volume = 0.0;
	remove();
}

float Sound::render() {
	if (waveform != Waveform::NONE) {
		return renderSynth();
	}
	return renderSample();
}

float Sound::renderSynth() {
	float now = audio->timestamp;

	if (playing && !isnan(duration) && (now - timestamp) >= duration) {
		noteOff();
	}

	if (playing) {
		float elapsed = now - timestamp;
		if (attack > 0 && elapsed < attack) {
			volume = elapsed / attack;
		} else if (decay > 0 && elapsed < attack + decay) {
			float decayElapsed = elapsed - attack;
			volume = 1.0 + (sustain - 1.0) * (decayElapsed / decay);
		} else {
			volume = sustain;
		}
	} else {
		float released = now - releaseTimestamp;
		if (release <= 0 || released >= release) {
			volume = 0.0;
			remove();
			return 0.0;
		}
		volume = releaseVolume * (1.0 - released / release);
	}

	float value = 0.0;
	switch (waveform) {
		case Waveform::SINUS:
			value = sin(2 * M_PI * phase);
			break;
		case Waveform::SQUARE:
			value = phase < 0.5 ? 1.0 : -1.0;
			break;
		case Waveform::SAWTOOTH:
			value = 2 * phase - 1.0;
			break;
		case Waveform::REVERSE_SAWTOOTH:
			value = 1.0 - 2 * phase;
			break;
		case Waveform::NOISE: {
			float step = floor((now - timestamp) * frequency);
			float n = sin(step * 12.9898) * 43758.5453;
			value = 2.0 * (n - floor(n)) - 1.0;
			break;
		}
		case Waveform::NONE:
			break;
	}

	if (lfoDestination == LFODestination::PITCH) {
		LFO& source = lfo;
		float freq = frequency * (1.0 + lfoAmount * source.render());
		phase = fmod(phase + freq / audio->sampleRate, 1.0);
		value *= volume;
	} else {
		phase = fmod(phase + frequency / audio->sampleRate, 1.0);

		if (lfoDestination == LFODestination::VOLUME) {
			LFO& source = lfo;
			value *= volume * lfoAmount * source.render();
		} else if (lfoDestination == LFODestination::CUTOFF) {
			LFO& source = lfo;
			float cutoff = filter.cutoff * (1.0 + lfoAmount * source.render());
			value = filter.process(value, cutoff) * volume;
		} else {
			value *= volume;
		}
	}

	return value;
}

float Sound::renderSample() {
	if (!playing) {
		return 0.0;
	}

	if (sample->length == 0) {
		stop();
		return 0.0;
	}

	float now = audio->timestamp;
	float elapsed = now - timestamp;
	if (elapsed >= duration) {
		if (!loop) {
			stop();
			return 0.0;
		}
		timestamp = now;
		position = 0.0;
		elapsed = 0.0;
	}

	if (position >= sample->length) {
		return 0.0;
	}

	int index = (int)position;
	float fraction = position - index;
	float a = sample->data[index];
	float b = index + 1 < sample->length ? sample->data[index + 1] : 0.0;
	float value = a + (b - a) * fraction;

	position += rate;

	if (lfoDestination == LFODestination::VOLUME) {
		LFO& source = lfo;
		value *= volume * lfoAmount * source.render();
	} else if (lfoDestination == LFODestination::CUTOFF) {
		LFO& source = lfo;
		float cutoff = filter.cutoff * (1.0 + lfoAmount * source.render());
		value = filter.process(value, cutoff) * volume;
	} else if (lfoDestination == LFODestination::PITCH) {
		LFO& source = lfo;
		float r = rate * (1.0 + lfoAmount * source.render());
		position += r - rate;
		value *= volume;
	} else {
		value *= volume;
	}

	return value;
}
