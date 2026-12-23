#include <assert.h>
#include <math.h>
#include <stdint.h>

#include "../kernal/kernal.h"
// the tests look at the private state too
#define private public
#include "../kernal/vco.h"
#undef private

#define EPSILON 0.0001f

uint32_t GETTIME() {
	return 0;
}

float RANDOM() {
	return 0;
}

int main() {
	// value always stays within [-1, 1), for any frequency, control, and amount
	VCO vco;
	vco.frequency = 7040;
	vco.waveform = WaveformType::SAWTOOTH;
	vco.control = 1;
	vco.amount = 1;
	for (int i = 0; i < 100000; i++) {
		vco.render();
		assert(vco.audio_out >= -1.0f && vco.audio_out < 1.0f);
	}
	// a single step's new phase and value match the formula recomputed independently
	vco = VCO();
	vco.phase = 1.23456f;
	vco.frequency = 440;
	vco.waveform = WaveformType::SAWTOOTH;
	vco.render();
	float freq = 440.0f;
	float expected_phase = 1.23456f + (freq * 2 * PI) / SAMPLERATE;
	if (expected_phase >= 2 * PI)
		expected_phase -= 2 * PI;
	float expected_value = (expected_phase / (2 * PI)) * 2.0f - 1.0f;
	assert(fabsf(vco.phase - expected_phase) < EPSILON);
	assert(fabsf(vco.audio_out - expected_value) < EPSILON);
	// a phase just under 2*PI wraps to a small positive value instead of staying at or above 2*PI
	vco = VCO();
	vco.phase = 2 * PI - 0.001f;
	vco.frequency = 1000;
	vco.render();
	freq = 1000.0f;
	expected_phase = (2 * PI - 0.001f) + (freq * 2 * PI) / SAMPLERATE;
	expected_phase -= 2 * PI;
	assert(fabsf(vco.phase - expected_phase) < EPSILON);
	assert(vco.phase >= 0 && vco.phase < 2 * PI);
	// control or amount at zero leaves the increment identical to the unmodulated case
	vco = VCO();
	vco.phase = 0.5f;
	vco.frequency = 220;
	vco.control = 1;
	vco.amount = 0;
	vco.render();
	expected_phase = 0.5f + (220.0f * 2 * PI) / SAMPLERATE;
	assert(fabsf(vco.phase - expected_phase) < EPSILON);
	// a nonzero control and amount shift frequency by 2^(control * amount * FREQUENCY_RANGE), in octaves
	vco = VCO();
	vco.phase = 0.5f;
	vco.frequency = 220;
	vco.control = 0.5f;
	vco.amount = 0.2f;
	vco.render();
	freq = 220.0f * powf(2.0f, 0.5f * 0.2f * FREQUENCY_RANGE);
	expected_phase = 0.5f + (freq * 2 * PI) / SAMPLERATE;
	assert(fabsf(vco.phase - expected_phase) < EPSILON);
	// a zero frequency with no modulation leaves phase frozen, value fixed at -1 forever
	vco = VCO();
	vco.frequency = 0;
	vco.waveform = WaveformType::SAWTOOTH;
	for (int i = 0; i < 1000; i++) {
		vco.render();
		assert(vco.phase == 0.0f);
		assert(vco.audio_out == -1.0f);
	}
	// the exponential formula can never make frequency negative or zero, even under
	// maximal negative modulation (or amount pushed far past its nominal [0,1] range)
	vco = VCO();
	vco.phase = 1.0f;
	vco.frequency = 100;
	vco.control = -1.0f;
	vco.amount = 10.0f;
	vco.render();
	freq = 100.0f * powf(2.0f, -1.0f * 10.0f * FREQUENCY_RANGE);
	expected_phase = 1.0f + (freq * 2 * PI) / SAMPLERATE;
	if (expected_phase >= 2 * PI)
		expected_phase -= 2 * PI;
	assert(freq > 0.0f);
	assert(fabsf(vco.phase - expected_phase) < EPSILON);
	return 0;
}
