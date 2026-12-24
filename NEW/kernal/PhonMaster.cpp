#include "PhonMaster.h"

#include <math.h>

PhonMaster phonMaster;

void PhonMaster::play(const Bleep &bleep, uint32_t time) {
	next(time).play(bleep, time);
}

void PhonMaster::play(const Blop &blop, uint32_t time) {
	next(time).play(blop, time);
}

void PhonMaster::render(uint32_t time) {
	float sum = 0;
	for (Phon &phon : program)
		sum += phon.render(time);
	uroboros.write(tanhf(sum));
}

void PhonMaster::silence() {
	uroboros.write(0);
}

void PhonMaster::clear() {
	for (Phon &phon : program)
		phon = Phon();
}

Phon &PhonMaster::next(uint32_t time) {
	Phon *oldest = &program[0];
	for (Phon &phon : program) {
		if (!phon.bleep && !phon.blop)
			return phon;
		if (time - phon.start > time - oldest->start)
			oldest = &phon;
	}
	return *oldest;
}
