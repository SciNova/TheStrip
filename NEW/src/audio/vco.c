#include "vco.h"

#include <math.h>
#include <stdlib.h>

void vco_render(VCO *vco) {
	float freq = vco->frequency * powf(2.0f, vco->control * vco->amount * FREQUENCY_RANGE);
	vco->phase_ += (freq * 2 * PI) / SAMPLERATE;
	if (vco->phase_ >= 2 * PI)
		vco->phase_ -= 2 * PI;
	float fraction = vco->phase_ / (2 * PI);
	switch (vco->waveform) {
		case WAVEFORM_NONE:
			vco->audio_out = 0;
			break;
		case WAVEFORM_SINUS:
			vco->audio_out = sinf(2 * PI * fraction);
			break;
		case WAVEFORM_SQUARE:
			vco->audio_out = fraction < 0.5f ? 1.0f : -1.0f;
			break;
		case WAVEFORM_SAWTOOTH:
			vco->audio_out = 2 * fraction - 1.0f;
			break;
		case WAVEFORM_NOISE:
			vco->audio_out = (float)rand() / RAND_MAX * 2 - 1;
			break;
	}
}
