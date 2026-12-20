#include "adsr.hpp"

#include "kernal.hpp"

float ADSR::envelopeValue(uint32_t t) {
	Envelope &envelope = this->envelope;
	if (envelope.attack != 0 && t < envelope.attack)
		return (float)t / envelope.attack;
	if (envelope.decay != 0 && t < envelope.attack + envelope.decay)
		return 1.0f - (float)(t - envelope.attack) / envelope.decay * (1.0f - envelope.sustain);
	return envelope.sustain;
}

void ADSR::render() {
	uint32_t time = kernal.time - start;
	Envelope &envelope = this->envelope;
	float level;
	if (envelope.duration != 0 && time >= envelope.duration) {
		uint32_t release_time = time - envelope.duration;
		float start_value = envelopeValue(envelope.duration);
		if (envelope.release != 0 && release_time < envelope.release)
			level = start_value * (1.0f - (float)release_time / envelope.release);
		else
			level = 0;
	} else {
		level = envelopeValue(time);
	}
	audio_out = audio_in * level;
}

void ADSR::release() {
	envelope.duration = kernal.time - start;
}
