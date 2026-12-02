#include "SoundEvent.h"
#include "Note.h"
#include "Waveform.h"
#include "Sample.h"
#include <math.h>

SoundEvent::SoundEvent(Patch* sound, int note, int position, float duration, float volume, float offset) {
	this->sound = sound;
	this->note = note;
	this->position = position;
	this->duration = duration;
	this->volume = volume;
	this->offset = offset;
	samplePosition = !isnan(offset) ? offset : 0.0;
}

float SoundEvent::render() {
	if (sound && sound->sample) {
		return renderSample();
	}
	return renderSynth();
}

float SoundEvent::renderSynth() {
	float frequency = Note::frequency(note);

	float attack = sound ? sound->attack : 0.0;
	float decay = sound ? sound->decay : 0.0;
	float sustain = sound ? sound->sustain : 1.0;
	if (isnan(attack)) attack = 0.0;
	if (isnan(decay)) decay = 0.0;
	if (isnan(sustain)) sustain = 1.0;

	float envelope;
	envelope = sustain;

	float phaseTime = (!isnan(offset) ? offset : 0.0);
	float phase = fmod(phaseTime * frequency, 1.0);
	if (phase < 0) {
		phase += 1.0;
	}

	float value;
	Waveform waveform = sound ? sound->waveform : Waveform::NONE;
	switch (waveform) {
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
			float step = floor(phaseTime * frequency);
			float n = sin(step * 12.9898) * 43758.5453;
			value = 2.0 * (n - floor(n)) - 1.0;
			break;
		}
		default:
			value = sin(2 * M_PI * phase);
	}

	return value * envelope * volume;
}

float SoundEvent::renderSample() {
	Sample* data = sound->sample;
	if (!data || data->length == 0) {
		return 0.0;
	}

	float rate = Note::frequency(note) / Note::frequency(Note::C2);
	samplePosition += rate;

	if (samplePosition < 0 || samplePosition >= data->length) {
		return 0.0;
	}

	int index = (int)samplePosition;
	float fraction = samplePosition - index;
	float a = data->data[index];
	float b = index + 1 < data->length ? data->data[index + 1] : 0.0;
	return (a + (b - a) * fraction) * volume;
}
