#ifndef VCF_HPP
#define VCF_HPP

#include "vco.hpp"

constexpr float RESONANCE_RANGE = 0.98f;

class VCF {
public:
	float audio_in = 0;
	float cutoff = 0;
	float resonance = 0;
	float control = 0;
	float amount = 0;
	float audio_out = 0;

	void render();

private:
	float lp = 0;
	float bp = 0;
};

#endif
