import { SD } from './sd.js';
import './audio.js';

export class Sys {
	constructor() {
		this.sd = new SD();
	}

	static loop() {
		SD.loop();
	}
}

export const sys = new Sys();
