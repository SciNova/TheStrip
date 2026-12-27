import { CROWD_CHEERING } from './CROWD_CHEERING.js';
import { CROWD_BOOING } from './CROWD_BOOING.js';

export class Sample {
	constructor() {
		this.size = 0;
		this.data = null;
	}
}

export class Audio {
	constructor() {
		this.samples = [new Sample(), new Sample()];
		this.samples[0].size = CROWD_CHEERING.byteLength;
		this.samples[0].data = CROWD_CHEERING;
		this.samples[1].size = CROWD_BOOING.byteLength;
		this.samples[1].data = CROWD_BOOING;
	}
}

export const audio = new Audio();
