import { POLYPHONY } from './config.js';
import { Uroboros } from './Uroboros.js';
import { Phon } from './Phon.js';

export class PhonMaster {
	program = Array.from({ length: POLYPHONY }, () => new Phon());
	uroboros = new Uroboros();

	playBleep(bleep, time) {
		this.#next(time).playBleep(bleep, time);
	}

	playBlop(blop, time) {
		this.#next(time).playBlop(blop, time);
	}

	render(time) {
		let sum = 0;
		for (const phon of this.program)
			sum += phon.render(time);
		this.uroboros.write(Math.tanh(sum));
	}

	silence() {
		this.uroboros.write(0);
	}

	clear() {
		for (const phon of this.program) {
			phon.bleep = null;
			phon.blop = null;
		}
	}

	#next(time) {
		let oldest = this.program[0];
		for (const phon of this.program) {
			if (!phon.bleep && !phon.blop)
				return phon;
			if (((time - phon.start) >>> 0) > ((time - oldest.start) >>> 0))
				oldest = phon;
		}
		return oldest;
	}
}

export const phonMaster = new PhonMaster();
