#include "vco.h"

#include <math.h>

#include "config.h"
#include "kernal.h"

void VCO::render() {
	float freq = frequency * powf(2.0f, control * amount * FREQUENCY_RANGE);
	phase += (freq * 2 * PI) / SAMPLERATE;
	if (phase >= 2 * PI) {
		phase -= 2 * PI;
		if (waveform == WaveformType::NOISE)
			noise = RANDOM() * 2 - 1;
	}
	float fraction = phase / (2 * PI);
	switch (waveform) {
		case WaveformType::NONE:
			audio_out = 0;
			break;
		case WaveformType::SINUS:
			audio_out = sinf(2 * PI * fraction);
			break;
		case WaveformType::SQUARE:
			audio_out = fraction < 0.5f ? 1.0f : -1.0f;
			break;
		case WaveformType::SAWTOOTH:
			audio_out = 2 * fraction - 1.0f;
			break;
		case WaveformType::NOISE:
			audio_out = noise;
			break;
		case WaveformType::WASTOOTH:
			audio_out = 1.0f - 2 * fraction;
			break;
		case WaveformType::NISUS:
			audio_out = -sinf(2 * PI * fraction);
			break;
		case WaveformType::SUARQE:
			audio_out = fraction < 0.5f ? -1.0f : 1.0f;
			break;
	}
}
