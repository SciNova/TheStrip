import { Audio as CoreAudio } from '../../../core/audio/Audio.js';

export class Game {
	constructor() {
		this.sounds = new Array(CoreAudio.CHANNELS).fill(null);
		this.trackers = [];
		this.freeChannels = CoreAudio.CHANNELS;
	}
}
