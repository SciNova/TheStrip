import { Audio as CoreAudio } from '../../core/audio/Audio.js';
import { LFODestination } from '../../core/audio/LFODestination.js';
import { Sample } from '../../core/audio/Sample.js';
import { Clock } from '../../core/Clock.js';

const SYSTEM_SAMPLE_FILES = ['CROWD_BOOING.wav', 'CROWD_CHEERING.wav'];

export class Audio extends CoreAudio {
	constructor(system) {
		super(system);
		this.clock = new Clock();
		this.context = null;
		this.node = null;
		this.samples = [];
		this._nextCustomId = SYSTEM_SAMPLE_FILES.length;
	}

	loadSamples() {
		if (this.samples.length > 0) {
			return;
		}

		this.samples = new Array(SYSTEM_SAMPLE_FILES.length).fill(null);
		SYSTEM_SAMPLE_FILES.forEach((file, id) => {
			Sample.load('/v0/sounds/' + file).then((sample) => {
				this.samples[id] = sample;
				console.log('loaded sample', id, file, sample.data.length, 'frames');
				this.postMessage({ type: 'sampleData', id, data: sample.data }, [sample.data.buffer]);
			}).catch((error) => {
				console.error('failed to load sample', id, file, error);
			});
		});
	}

	play(sound) {
		this.postMessage({ action: 'play', sound });
	}

	playNote(note, waveform, duration = null, attack = null, decay = null, sustain = null, release = null,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = null, lfoAmount = null,
		cutoff = null, resonance = null, channel = null) {
		this.postMessage({
			action: 'playNote', note, waveform, duration, attack, decay, sustain, release,
			lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance, channel,
		});
	}

	playCustom(frequency, waveform = null, duration = null, attack = null, decay = null, sustain = null, release = null,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = null, lfoAmount = null,
		cutoff = null, resonance = null, channel = null) {
		this.postMessage({
			action: 'playCustom', frequency, waveform, duration, attack, decay, sustain, release,
			lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance, channel,
		});
	}

	noteOff(channel = null) {
		this.postMessage({ action: 'noteOff', channel });
	}

	playSample(sample, note = null, rate = null, loop = false, duration = null, volume = 1.0,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = LFODestination.NONE, lfoAmount = 1.0,
		cutoff = null, resonance = null, offset = null, channel = null) {
		this.postMessage({
			action: 'playSample', sample, note, rate, loop, duration, volume,
			lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, cutoff, resonance, offset, channel,
		});
	}

	loop() {
		if (this.system.paused) {
			return;
		}
		for (const tracker of this.active.trackers) {
			if (tracker.playing && !tracker.paused) {
				tracker.render();
			}
		}
	}

	handleMessage(event) {
	}

	postMessage(message, transfer) {
		if (!this.node) {
			return;
		}
		this.node.port.postMessage(message, transfer);
	}

	stop() {
		this.postMessage({ action: 'stop' });
	}
}
