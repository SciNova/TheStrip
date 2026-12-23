#ifndef VCO_H
#define VCO_H

#include "config.h"

#define PI 3.14159265358979323846f
#define FREQUENCY_RANGE 1.0f

typedef enum {
	WAVEFORM_NONE = 0,
	WAVEFORM_SINUS,
	WAVEFORM_SQUARE,
	WAVEFORM_SAWTOOTH,
	WAVEFORM_NOISE,
} WaveformType;

typedef struct {
	float frequency;
	WaveformType waveform;
	float control;
	float amount;
	float audio_out;
	float phase_;
} VCO;

void vco_render(VCO *vco);

#endif
