import { SAMPLERATE } from './config.js';

const PI = Math.PI;
const FREQUENCY_RANGE = 1.0;

export const WaveformType = {
	NONE: 0,
	SINUS: 1,
	SQUARE: 2,
	SAWTOOTH: 3,
	NOISE: 4,
	WASTOOTH: 5,
	NISUS: 6,
	SUARQE: 7,
};

export class VCO {
	frequency = 0;
	waveform = WaveformType.NONE;
	control = 0;
	amount = 0;
	audio_out = 0;
	#phase = 0;
	#noise = 0;

	render() {
		const freq = this.frequency * Math.pow(2, this.control * this.amount * FREQUENCY_RANGE);
		this.#phase += (freq * 2 * PI) / SAMPLERATE;
		if (this.#phase >= 2 * PI) {
			this.#phase -= 2 * PI;
			if (this.waveform === WaveformType.NOISE)
				this.#noise = RANDOM() * 2 - 1;
		}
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
				this.audio_out = this.#noise;
				break;
			case WaveformType.WASTOOTH:
				this.audio_out = 1 - 2 * fraction;
				break;
			case WaveformType.NISUS:
				this.audio_out = -Math.sin(2 * PI * fraction);
				break;
			case WaveformType.SUARQE:
				this.audio_out = fraction < 0.5 ? -1 : 1;
				break;
		}
	}
}

export { FREQUENCY_RANGE };
