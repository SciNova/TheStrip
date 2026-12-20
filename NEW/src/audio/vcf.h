#ifndef VCF_H
#define VCF_H

#include "common.h"
#include "vco.h"

#define RESONANCE_RANGE 0.98f

typedef struct {
	float audio_in;
	float cutoff;
	float resonance;
	float control;
	float amount;
	float audio_out;
	float lp_;
	float bp_;
} VCF;

void vcf_render(VCF *vcf);

#endif
