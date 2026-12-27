#ifndef PHON_MASTER_H
#define PHON_MASTER_H

#include <stdint.h>

#include "Uroboros.h"
#include "Phon.h"
#include "config.h"

class PhonMaster {
public:
	Phon program[POLYPHONY];
	Uroboros uroboros;

	void play(const Bleep &bleep, uint32_t time);
	void play(const Blop &blop, uint32_t time);

	void render(uint32_t time);
	void silence();
	void clear();

private:
	Phon &next(uint32_t time);
};

extern PhonMaster phonMaster;

#endif
