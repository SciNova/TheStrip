import { kernal } from '../core/kernal.js';

export class Envelope {
	attack = 0;
	decay = 0;
	sustain = 0;
	release = 0;
	duration = 0;
}

export class ADSR {
	audio_in = 0;
	start = 0;
	envelope = new Envelope();
	audio_out = 0;

	#envelopeValue(t) {
		const envelope = this.envelope;
		if (envelope.attack !== 0 && t < envelope.attack)
			return t / envelope.attack;
		if (envelope.decay !== 0 && t < envelope.attack + envelope.decay)
			return 1 - ((t - envelope.attack) / envelope.decay) * (1 - envelope.sustain);
		return envelope.sustain;
	}

	render() {
		const time = (kernal.time - this.start) >>> 0;
		const envelope = this.envelope;
		let level;
		if (envelope.duration !== 0 && time >= envelope.duration) {
			const releaseTime = time - envelope.duration;
			const startValue = this.#envelopeValue(envelope.duration);
			if (envelope.release !== 0 && releaseTime < envelope.release)
				level = startValue * (1 - releaseTime / envelope.release);
			else
				level = 0;
		} else {
			level = this.#envelopeValue(time);
		}
		this.audio_out = this.audio_in * level;
	}

	release() {
		this.envelope.duration = (kernal.time - this.start) >>> 0;
	}
}
