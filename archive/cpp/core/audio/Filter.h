#pragma once

class Audio;

class Filter {
public:
	Audio* audio;
	float cutoff;
	float resonance;
	float low;
	float band;

	Filter(Audio* audio, float cutoff = 800.0, float resonance = 0.3);

	float process(float input);
	float process(float input, float cutoff);
};
