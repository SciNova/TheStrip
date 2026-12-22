import { SAMPLERATE } from '../core/config.js';
import { FREQUENCY_RANGE } from './vco.js';

const PI = Math.PI;
const RESONANCE_RANGE = 0.98;

export class VCF {
	audio_in = 0;
	cutoff = 0;
	resonance = 0;
	control = 0;
	amount = 0;
	audio_out = 0;
	#lp = 0;
	#bp = 0;

	render() {
		let cutoff = this.cutoff * Math.pow(2, this.control * this.amount * FREQUENCY_RANGE);
		if (cutoff < 20)
			cutoff = 20;
		if (cutoff > SAMPLERATE * 0.22)
			cutoff = SAMPLERATE * 0.22;
		const resonance = this.resonance * RESONANCE_RANGE;
		const q = 1 - resonance;
		let f = (2 * PI * cutoff) / SAMPLERATE;
		if (f > 1)
			f = 1;
		for (let oversample = 0; oversample < 2; oversample++) {
			const hp = this.audio_in - this.#lp - q * this.#bp;
			this.#bp += f * 0.5 * hp;
			this.#lp += f * 0.5 * this.#bp;
		}
		this.audio_out = this.#lp;
	}
}
