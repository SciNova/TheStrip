#ifndef ADSR_H
#define ADSR_H

#include <stdint.h>

typedef struct {
	uint32_t attack;
	uint32_t decay;
	float sustain;
	uint32_t release;
	uint32_t duration;
} Envelope;

typedef struct {
	float audio_in;
	uint32_t start;
	Envelope envelope;
	float audio_out;
} ADSR;

void adsr_render(ADSR *adsr);
void adsr_release(ADSR *adsr);

#endif
