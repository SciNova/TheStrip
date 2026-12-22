import { SAMPLERATE } from './config.js';
import { kernal } from '../core/kernal.js';

const PI = Math.PI;
const FREQUENCY_RANGE = 1.0;

export const WaveformType = {
	NONE: 0,
	SINUS: 1,
	SQUARE: 2,
	SAWTOOTH: 3,
	NOISE: 4,
};

export class VCO {
	frequency = 0;
	waveform = WaveformType.NONE;
	control = 0;
	amount = 0;
	audio_out = 0;
	#phase = 0;

	render() {
		const freq = this.frequency * Math.pow(2, this.control * this.amount * FREQUENCY_RANGE);
		this.#phase += (freq * 2 * PI) / SAMPLERATE;
		if (this.#phase >= 2 * PI)
			this.#phase -= 2 * PI;
		const fraction = this.#phase / (2 * PI);
		switch (this.waveform) {
			case WaveformType.NONE:
				this.audio_out = 0;
				break;
			case WaveformType.SINUS:
				this.audio_out = Math.sin(2 * PI * fraction);
				break;
			case WaveformType.SQUARE:
				this.audio_out = fraction < 0.5 ? 1 : -1;
				break;
			case WaveformType.SAWTOOTH:
				this.audio_out = 2 * fraction - 1;
				break;
			case WaveformType.NOISE:
				this.audio_out = kernal.rnd() * 2 - 1;
				break;
		}
	}
}

export { FREQUENCY_RANGE };
