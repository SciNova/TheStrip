#include "adsr.h"

#include "kernal.h"

static float envelope_value(Envelope *envelope, uint32_t t) {
	if (envelope->attack != 0 && t < envelope->attack)
		return (float)t / envelope->attack;
	if (envelope->decay != 0 && t < envelope->attack + envelope->decay)
		return 1.0f - (float)(t - envelope->attack) / envelope->decay * (1.0f - envelope->sustain);
	return envelope->sustain;
}

void adsr_render(ADSR *adsr) {
	uint32_t time = kernal.time - adsr->start;
	float level;
	if (adsr->envelope.duration != 0 && time >= adsr->envelope.duration) {
		uint32_t release_time = time - adsr->envelope.duration;
		float start_value = envelope_value(&adsr->envelope, adsr->envelope.duration);
		if (adsr->envelope.release != 0 && release_time < adsr->envelope.release)
			level = start_value * (1.0f - (float)release_time / adsr->envelope.release);
		else
			level = 0;
	} else {
		level = envelope_value(&adsr->envelope, time);
	}
	adsr->audio_out = adsr->audio_in * level;
}

void adsr_release(ADSR *adsr) {
	adsr->envelope.duration = kernal.time - adsr->start;
}
