#ifndef PHON_H
#define PHON_H

#include <stdint.h>

#include "../programs/Bleep.h"
#include "../programs/Blop.h"
#include "adsr.h"
#include "vca.h"
#include "vcf.h"
#include "vco.h"

class Phon {
public:
	uint32_t start = 0;
	const Bleep *bleep = nullptr;
	const Blop *blop = nullptr;

	VCO vco;
	VCO lfo;
	VCF vcf;
	VCA vca;
	ADSR adsr;

	void play(const Bleep &bleep, uint32_t time);
	void play(const Blop &blop, uint32_t time);

	float render(uint32_t time);

private:
	float renderBleep(uint32_t time);
	float renderBlop(uint32_t time);
};

#endif
