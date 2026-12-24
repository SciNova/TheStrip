import { LFODestination } from '../../programs/Bleep.js';
import { SAMPLERATE } from './config.js';
import { ADSR, Envelope } from './adsr.js';
import { VCA } from './vca.js';
import { VCF } from './vcf.js';
import { VCO } from './vco.js';

export class Phon {
	start = 0;
	bleep = null;
	blop = null;

	vco = null;
	lfo = null;
	vcf = null;
	vca = null;
	adsr = null;

	playBleep(bleep, time) {
		this.start = time;
		this.bleep = bleep;
		this.blop = null;

		this.vco = new VCO();
		this.lfo = new VCO();
		this.vcf = new VCF();
		this.vca = new VCA();
		this.adsr = new ADSR();

		this.vco.waveform = bleep.waveform;
		this.vco.frequency = bleep.frequency;
		this.lfo.waveform = bleep.lfo.waveform;
		this.lfo.frequency = bleep.lfo.frequency;
		this.vcf.cutoff = bleep.filter.cutoff;
		this.vcf.resonance = bleep.filter.resonance;
		this.adsr.envelope = Object.assign(new Envelope(), bleep.envelope);

		switch (bleep.lfo.destination) {
			case LFODestination.PITCH: this.vco.amount = bleep.lfo.amount; break;
			case LFODestination.VOLUME: this.vca.amount = bleep.lfo.amount; break;
			case LFODestination.CUTOFF: this.vcf.amount = bleep.lfo.amount; break;
		}
	}

	playBlop(blop, time) {
		this.start = time;
		this.bleep = null;
		this.blop = blop;
	}

	render(time) {
		if (this.bleep)
			return this.#renderBleep((time - this.start) >>> 0);
		if (this.blop)
			return this.#renderBlop((time - this.start) >>> 0);
		return 0;
	}

	#renderBleep(time) {
		const envelope = this.adsr.envelope;
		if (envelope.duration !== 0 && time >= envelope.duration + envelope.release) {
			this.bleep = null;
			return 0;
		}

		if (this.bleep.lfo.amount !== 0)
			this.lfo.render();
		this.vco.control = this.lfo.audio_out;
		this.vcf.control = this.lfo.audio_out;
		this.vca.control = this.lfo.audio_out;

		this.vco.render();
		let sample = this.vco.audio_out;
		if (this.vcf.cutoff !== 0) {
			this.vcf.audio_in = sample;
			this.vcf.render();
			sample = this.vcf.audio_out;
		}
		this.adsr.audio_in = sample;
		this.adsr.render(time);
		this.vca.audio_in = this.adsr.audio_out;
		this.vca.render();
		return this.vca.audio_out * this.bleep.volume;
	}

	#renderBlop(time) {
		const position = Math.round(time * SAMPLERATE / 1000000);
		if (position >= this.blop.size) {
			this.blop = null;
			return 0;
		}
		return this.blop.data[position] / 32768;
	}
}
