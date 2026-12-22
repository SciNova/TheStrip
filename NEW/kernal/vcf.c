#include "vcf.h"

#include <math.h>

void vcf_render(VCF *vcf) {
	float cutoff = vcf->cutoff * powf(2.0f, vcf->control * vcf->amount * FREQUENCY_RANGE);
	if (cutoff < 20.0f)
		cutoff = 20.0f;
	if (cutoff > SAMPLERATE * 0.22f)
		cutoff = SAMPLERATE * 0.22f;
	float resonance = vcf->resonance * RESONANCE_RANGE;
	float q = 1.0f - resonance;
	float f = (2 * PI * cutoff) / SAMPLERATE;
	if (f > 1.0f)
		f = 1.0f;
	for (int oversample = 0; oversample < 2; oversample++) {
		float hp = vcf->audio_in - vcf->lp_ - q * vcf->bp_;
		vcf->bp_ += (f * 0.5f) * hp;
		vcf->lp_ += (f * 0.5f) * vcf->bp_;
	}
	vcf->audio_out = vcf->lp_;
}
