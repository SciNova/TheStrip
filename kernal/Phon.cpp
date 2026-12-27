#include "Phon.h"

#include <math.h>

#include "config.h"

void Phon::play(const Bleep &bleep, uint32_t time) {
	*this = Phon();
	this->start = time;
	this->bleep = &bleep;

	vco.waveform = bleep.waveform;
	vco.frequency = bleep.frequency;
	lfo.waveform = bleep.lfo.waveform;
	lfo.frequency = bleep.lfo.frequency;
	vcf.cutoff = bleep.filter.cutoff;
	vcf.resonance = bleep.filter.resonance;
	adsr.envelope = bleep.envelope;

	switch (bleep.lfo.destination) {
		case LFODestination::PITCH: vco.amount = bleep.lfo.amount; break;
		case LFODestination::VOLUME: vca.amount = bleep.lfo.amount; break;
		case LFODestination::CUTOFF: vcf.amount = bleep.lfo.amount; break;
	}
}

void Phon::play(const Blop &blop, uint32_t time) {
	*this = Phon();
	this->start = time;
	this->blop = &blop;
}

float Phon::render(uint32_t time) {
	if (bleep)
		return renderBleep(time - start);
	if (blop)
		return renderBlop(time - start);
	return 0;
}

float Phon::renderBleep(uint32_t time) {
	const Envelope &envelope = adsr.envelope;
	if (envelope.duration != 0 && time >= envelope.duration + envelope.release) {
		bleep = nullptr;
		return 0;
	}

	if (bleep->lfo.amount != 0)
		lfo.render();
	vco.control = lfo.audio_out;
	vcf.control = lfo.audio_out;
	vca.control = lfo.audio_out;

	vco.render();
	float sample = vco.audio_out;
	if (vcf.cutoff != 0) {
		vcf.audio_in = sample;
		vcf.render();
		sample = vcf.audio_out;
	}
	adsr.audio_in = sample;
	adsr.render(time);
	vca.audio_in = adsr.audio_out;
	vca.render();
	return vca.audio_out * bleep->volume;
}

float Phon::renderBlop(uint32_t time) {
	uint32_t position = roundf(time * (SAMPLERATE / 1000000.0f));
	if (position >= blop->size) {
		blop = nullptr;
		return 0;
	}
	return blop->data[position] / 32768.0f;
}
