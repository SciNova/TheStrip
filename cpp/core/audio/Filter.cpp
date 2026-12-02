#include "Filter.h"
#include "Audio.h"
#include <math.h>

Filter::Filter(Audio* audio, float cutoff, float resonance) {
	this->audio = audio;
	this->cutoff = cutoff;
	this->resonance = resonance;
	low = 0.0;
	band = 0.0;
}

float Filter::process(float input) {
	return process(input, cutoff);
}

float Filter::process(float input, float cutoff) {
	float f = fmin(2 * sin(M_PI * cutoff / audio->sampleRate), 1.9);
	float q = 1.0 - resonance;
	float high = input - low - q * band;
	band += f * high;
	low += f * band;
	return low;
}
