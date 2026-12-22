import { CROWD_CHEERING } from '../../build/library/CROWD_CHEERING.js';
import { CROWD_BOOING } from '../../build/library/CROWD_BOOING.js';

export class AudioClip {
	constructor(data) {
		this.size = data.length;
		this.data = data;
	}
}

export class Library {
	static sounds = [new AudioClip(CROWD_CHEERING), new AudioClip(CROWD_BOOING)];
}
