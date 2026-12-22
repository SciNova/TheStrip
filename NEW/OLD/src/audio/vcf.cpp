#include "vcf.hpp"

#include <math.h>

#include "config.hpp"

void VCF::render() {
	float cutoff = this->cutoff * powf(2.0f, this->control * this->amount * FREQUENCY_RANGE);
	if (cutoff < 20.0f)
		cutoff = 20.0f;
	if (cutoff > SAMPLERATE * 0.22f)
		cutoff = SAMPLERATE * 0.22f;
	float resonance = this->resonance * RESONANCE_RANGE;
	float q = 1.0f - resonance;
	float f = (2 * PI * cutoff) / SAMPLERATE;
	if (f > 1.0f)
		f = 1.0f;
	for (int oversample = 0; oversample < 2; oversample++) {
		float hp = audio_in - lp - q * bp;
		bp += (f * 0.5f) * hp;
		lp += (f * 0.5f) * bp;
	}
	audio_out = lp;
}
