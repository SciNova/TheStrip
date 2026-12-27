import { Audio as CoreAudio } from '../../../core/audio/Audio.js';
import { Clock } from '../../../core/Clock.js';
import { Game } from './Game.js';

export class System {
	constructor() {
		this.clock = new Clock();
		this.audio = null;
		this.sounds = new Array(CoreAudio.CHANNELS).fill(null);
		this.trackers = [];
		this.freeChannels = CoreAudio.CHANNELS;
		this.game = null;
		this.paused = false;
		this.state = null;
	}

	loop() {
		this.clock.updateTime(currentTime);
		this.audio.active = this.state === 'GAME' && this.game ? this.game : this;
	}

	loadGame(gameId) {
		if (gameId === null) {
			this.game = null;
			this.audio.active = this;
			return;
		}
		if (this.game && this.game.id === gameId) {
			this.audio.active = this.game;
			return;
		}
		this.game = new Game();
		this.game.id = gameId;
		this.audio.active = this.game;
	}
}
