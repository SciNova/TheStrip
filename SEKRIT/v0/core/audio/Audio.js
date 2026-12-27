import { Sound } from './Sound.js';
import { LFODestination } from './LFODestination.js';
import { Clock } from '../Clock.js';

export class Audio {
	static CHANNELS = 10;

	constructor(system) {
		this.sampleRate = 48000;
		this.system = system;
		this.clock = new Clock();
		this.timestamp = 0.0;
		this.channels = new Float32Array(Audio.CHANNELS);
		this.data = [];
		this.active = null;
		this._nextCustomId = 0;
	}

	allocateSampleId() {
		return this._nextCustomId++;
	}

	play(sound) {
		this.playCustom(sound.frequency, sound.waveform, sound.duration, sound.attack, sound.decay, sound.sustain, sound.release,
			sound.lfoWaveform, sound.lfoFrequency, sound.lfoDestination, sound.lfoAmount, sound.cutoff, sound.resonance);
	}

	playNote(note, waveform, duration = null, attack = null, decay = null, sustain = null, release = null,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = null, lfoAmount = null,
		cutoff = null, resonance = null, channel = null) {
		const sound = new Sound(this);
		sound.playNote(note, waveform, duration, attack, decay, sustain, release, lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance);
		this.active.sounds[channel ?? this.freeChannel()] = sound;
	}

	playCustom(frequency, waveform = null, duration = null, attack = null, decay = null, sustain = null, release = null,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = null, lfoAmount = null,
		cutoff = null, resonance = null, channel = null) {
		const sound = new Sound(this);
		sound.playCustom(frequency, waveform, duration, attack, decay, sustain, release, lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance);
		this.active.sounds[channel ?? this.freeChannel()] = sound;
	}

	addTracker(tracker) {
		if (this.active.trackers.includes(tracker)) {
			return tracker.channel;
		}
		tracker.channel = Audio.CHANNELS - this.active.freeChannels;
		this.active.freeChannels -= tracker.channelCount;
		this.active.trackers.push(tracker);
		return tracker.channel;
	}

	removeTracker(tracker) {
		const index = this.active.trackers.indexOf(tracker);
		if (index !== -1) {
			this.active.trackers.splice(index, 1);
		}
		this.active.freeChannels += tracker.channelCount;
	}

	freeChannel() {
		const sounds = this.active.sounds;
		const freeChannels = this.active.freeChannels;
		let index = -1;
		for (let i = 0; i < freeChannels; i++) {
			if (!sounds[i]) {
				index = i;
				break;
			}
		}
		if (index === -1) {
			index = 0;
			for (let i = 1; i < freeChannels; i++) {
				if (sounds[i].timestamp < sounds[index].timestamp) {
					index = i;
				}
			}
		}
		return index;
	}

	playSample(sample, note = null, rate = null, loop = false, duration = null, volume = 1.0,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = LFODestination.NONE, lfoAmount = 1.0,
		cutoff = null, resonance = null, offset = null, channel = null) {
		const sound = new Sound(this);
		sound.playSample(sample, note, rate, loop, duration, volume, lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance, offset);
		this.active.sounds[channel ?? this.freeChannel()] = sound;
	}

	loop() {
	}

	render() {
		if (this.system.paused) {
			return 0.0;
		}
		const sounds = this.active.sounds;
		for (let i = 0; i < sounds.length; i++) {
			this.channels[i] = sounds[i] ? sounds[i].render() : 0.0;
		}
		for (const tracker of this.active.trackers) {
			if (tracker.playing && !tracker.paused) {
				tracker.render();
			} else {
				for (let c = 0; c < tracker.channelCount; c++) {
					this.channels[Audio.CHANNELS - 1 - (tracker.channel + c)] = 0.0;
				}
			}
		}

		let sum = 0.0;
		for (const value of this.channels) {
			sum += value;
		}

		this.timestamp += 1 / this.sampleRate;
		return sum;
	}

	noteOff(channel = null) {
		const sounds = this.active.sounds;
		if (channel !== null) {
			sounds[channel]?.noteOff();
			return;
		}
		for (const sound of sounds) {
			if (sound) {
				sound.noteOff();
			}
		}
	}

	stop() {
		const sounds = this.active.sounds;
		for (const sound of sounds) {
			if (sound) {
				sound.stop();
			}
		}
	}
}
