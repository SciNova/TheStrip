#include "audio.h"

#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846f

struct Audio audio;

void vco_render(VCO *vco) {
	float freq = vco->frequency + vco->control * vco->amount;
	vco->phase += (freq * 2 * PI) / SAMPLERATE;
	if (vco->phase >= 2 * PI)
		vco->phase -= 2 * PI;
	vco->value = (vco->phase / (2 * PI)) * 2.0f - 1.0f;
}

float sound_render(SoundInstance *sound) {
	// calculate lfo
	float seconds = (kernal.time - sound->start) / 1000000.0f;
	float phase = sound->sound.effect.frequency * seconds;
	float lfo = 0;
	switch (sound->sound.effect.waveform.type) {
		case WAVEFORM_NONE:
			lfo = 0;
			break;
		case WAVEFORM_SINUS:
			lfo = sinf(2 * PI * phase);
			break;
		case WAVEFORM_SQUARE:
			lfo = fmodf(phase, 1) < 0.5f ? 1 : -1;
			break;
		case WAVEFORM_SAWTOOTH:
			lfo = 2 * fmodf(phase, 1) - 1;
			break;
		case WAVEFORM_NOISE:
			lfo = (float)rand() / RAND_MAX * 2 - 1;
			break;
		case WAVEFORM_CUSTOM:
			// no formula yet for mapping frequency to a playback index through recorded data
			break;
	}

	// apply the effect to the main oscillator's parameters
	float frequency = sound->frequency;
	float duty_cycle = 0.5f;
	float phase_offset = 0;
	switch (sound->sound.effect.effect) {
		case EFFECT_FREQUENCY:
			frequency *= powf(2, sound->sound.effect.amount * lfo * FREQUENCY_RANGE);
			break;
		case EFFECT_DUTY_CYCLE:
			duty_cycle += sound->sound.effect.amount * lfo * DUTY_CYCLE_RANGE;
			break;
		case EFFECT_PHASE:
			phase_offset = sound->sound.effect.amount * lfo * PHASE_RANGE;
			break;
		case EFFECT_NONE:
		case EFFECT_VOLUME:
		case EFFECT_FILTER:
			break;
	}

	// calculate the main oscillator
	uint32_t clock = kernal.time - sound->start;
	uint32_t period = (uint32_t)(1000000.0f / frequency);
	phase = (clock % period) / (float)period + phase_offset;
	float value = 0;
	switch (sound->sound.waveform.type) {
		case WAVEFORM_NONE:
			value = 0;
			break;
		case WAVEFORM_SINUS:
			value = sinf(2 * PI * phase);
			break;
		case WAVEFORM_SQUARE:
			value = fmodf(phase, 1) < duty_cycle ? 1 : -1;
			break;
		case WAVEFORM_SAWTOOTH:
			value = 2 * fmodf(phase, 1) - 1;
			break;
		case WAVEFORM_NOISE:
			value = (float)rand() / RAND_MAX * 2 - 1;
			break;
		case WAVEFORM_CUSTOM:
			// no formula yet for mapping frequency to a playback index through recorded data
			break;
	}

	// apply the effect to the main oscillator's output
	switch (sound->sound.effect.effect) {
		case EFFECT_VOLUME:
			value *= 1 + sound->sound.effect.amount * lfo * VOLUME_RANGE;
			break;
		case EFFECT_NONE:
		case EFFECT_FREQUENCY:
		case EFFECT_DUTY_CYCLE:
		case EFFECT_PHASE:
		case EFFECT_FILTER:
			break;
	}
	return value;
}

void audio_render() {
	float outputs[POLYPHONY];
	for (int i = 0; i < POLYPHONY; i++)
		outputs[i] = sound_render(&audio.sounds[i]);
	float mix = 0;
	for (int i = 0; i < POLYPHONY; i++)
		mix += outputs[i];
	if (mix > 1)
		mix = 1;
	if (mix < -1)
		mix = -1;
	audio_push((AudioFrame)(mix * INT16_MAX));
}

void audio_push(AudioFrame sample) {
	audio.buffer[audio.head] = sample;
	audio.head = (audio.head + 1) % (BUFFER_SIZE * 2);
}

AudioFrame audio_consume() {
	AudioFrame sample = audio.buffer[audio.tail];
	audio.tail = (audio.tail + 1) % (BUFFER_SIZE * 2);
	return sample;
}
