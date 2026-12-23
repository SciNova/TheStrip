import { WaveformType } from '../kernal/js/vco.js';
import { Envelope } from '../kernal/js/adsr.js';

export const LFODestination = {
	PITCH: 0,
	VOLUME: 1,
	CUTOFF: 2,
};

export class Filter {
	cutoff = 0; // 0 = no filter
	resonance = 0;
}

export class LFO {
	waveform = WaveformType.NONE;
	frequency = 0;
	destination = LFODestination.PITCH;
	amount = 0;
}

export class Bleep {
	constructor(waveform, frequency, volume, envelope, filter = {}, lfo = {}) {
		this.waveform = waveform;
		this.frequency = frequency;
		this.volume = volume;
		this.envelope = Object.assign(new Envelope(), envelope);
		this.filter = Object.assign(new Filter(), filter);
		this.lfo = Object.assign(new LFO(), lfo);
	}
}
