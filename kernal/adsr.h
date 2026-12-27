#ifndef ADSR_H
#define ADSR_H

#include <stdint.h>

class Envelope {
public:
	uint32_t attack = 0;
	uint32_t decay = 0;
	float sustain = 0;
	uint32_t release = 0;
	uint32_t duration = 0;
};

class ADSR {
public:
	float audio_in = 0;
	Envelope envelope;
	float audio_out = 0;

	void render(uint32_t time);
	void release(uint32_t time);

private:
	float envelopeValue(uint32_t t);
};

#endif
