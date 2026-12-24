import { UROBOROS_SIZE } from './config.js';

export class Uroboros {
	samples = new Int16Array(UROBOROS_SIZE);
	head = 0;
	tail = 0;

	write(sample) {
		this.samples[this.head] = Math.trunc(sample * 32767);
		this.head = (this.head + 1) % UROBOROS_SIZE;
	}
}
