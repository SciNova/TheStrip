#include "../audio.h"

#include <assert.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EPSILON 0.0001

struct Kernal kernal;

int main() {
	// a NONE waveform always renders silence, whatever the frequency or elapsed time
	SoundInstance sound = {0};
	sound.sound.waveform.type = WAVEFORM_NONE;
	sound.frequency = 440;
	for (int i = 1; i <= 10; i++) {
		kernal.time = i * 1000;
		assert(sound_render(&sound) == 0);
	}

	// a CUSTOM waveform renders silence until a real playback formula exists
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_CUSTOM;
	sound.frequency = 440;
	for (int i = 1; i <= 10; i++) {
		kernal.time = i * 1000;
		assert(sound_render(&sound) == 0);
	}

	// a bare SINUS oscillator matches the same microsecond-modulo phase the code itself computes
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SINUS;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_NONE;
	uint32_t period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		float expected_phase = (kernal.time % period) / (float)period;
		float expected = sinf(2 * (float)PI * expected_phase);
		assert(fabsf(value - expected) < EPSILON);
	}

	// a bare SQUARE oscillator is always exactly 1 or -1, and flips at the 50% duty cycle point
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SQUARE;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_NONE;
	period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		assert(value == 1 || value == -1);
		float expected_phase = (kernal.time % period) / (float)period;
		float expected = expected_phase < 0.5f ? 1 : -1;
		assert(value == expected);
	}

	// a bare SAWTOOTH oscillator ramps linearly from -1 to 1 across every cycle
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SAWTOOTH;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_NONE;
	period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		float expected_phase = (kernal.time % period) / (float)period;
		float expected = 2 * expected_phase - 1;
		assert(fabsf(value - expected) < EPSILON);
	}

	// a bare NOISE oscillator always stays within [-1, 1]
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_NOISE;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_NONE;
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		assert(value >= -1 && value <= 1);
	}

	// a SINUS oscillator under a PHASE effect matches the same lfo-shifted phase the code itself computes
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SINUS;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_PHASE;
	sound.sound.effect.amount = 1;
	sound.sound.effect.waveform.type = WAVEFORM_SINUS;
	sound.sound.effect.frequency = 5;
	period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		float lfo_seconds = kernal.time / 1000000.0f;
		float lfo_phase = sound.sound.effect.frequency * lfo_seconds;
		float lfo = sinf(2 * (float)PI * lfo_phase);
		float phase_offset = sound.sound.effect.amount * lfo * PHASE_RANGE;
		float expected_phase = (kernal.time % period) / (float)period + phase_offset;
		float expected = sinf(2 * (float)PI * expected_phase);
		assert(fabsf(value - expected) < EPSILON);
	}

	// a SQUARE oscillator under a PHASE effect matches the same lfo-shifted phase the code itself computes
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SQUARE;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_PHASE;
	sound.sound.effect.amount = 1;
	sound.sound.effect.waveform.type = WAVEFORM_SINUS;
	sound.sound.effect.frequency = 5;
	period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		assert(value == 1 || value == -1);
		float lfo_seconds = kernal.time / 1000000.0f;
		float lfo_phase = sound.sound.effect.frequency * lfo_seconds;
		float lfo = sinf(2 * (float)PI * lfo_phase);
		float phase_offset = sound.sound.effect.amount * lfo * PHASE_RANGE;
		float expected_phase = (kernal.time % period) / (float)period + phase_offset;
		float expected = fmodf(expected_phase, 1) < 0.5f ? 1 : -1;
		assert(value == expected);
	}

	// a SAWTOOTH oscillator under a PHASE effect matches the same lfo-shifted phase the code itself computes
	sound = (SoundInstance){0};
	sound.sound.waveform.type = WAVEFORM_SAWTOOTH;
	sound.frequency = 100;
	sound.sound.effect.effect = EFFECT_PHASE;
	sound.sound.effect.amount = 1;
	sound.sound.effect.waveform.type = WAVEFORM_SINUS;
	sound.sound.effect.frequency = 5;
	period = (uint32_t)(1000000.0f / sound.frequency);
	for (int i = 1; i <= 1000; i++) {
		kernal.time = i * 1000;
		float value = sound_render(&sound);
		float lfo_seconds = kernal.time / 1000000.0f;
		float lfo_phase = sound.sound.effect.frequency * lfo_seconds;
		float lfo = sinf(2 * (float)PI * lfo_phase);
		float phase_offset = sound.sound.effect.amount * lfo * PHASE_RANGE;
		float expected_phase = (kernal.time % period) / (float)period + phase_offset;
		float expected = 2 * fmodf(expected_phase, 1) - 1;
		assert(fabsf(value - expected) < EPSILON);
	}

	return 0;
}
