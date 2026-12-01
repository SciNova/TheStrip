import { Audio as CoreAudio } from '../core/audio/Audio.js';
import { Tracker as BaseTracker } from '../core/audio/Tracker.js';
import { LFODestination } from '../core/audio/LFODestination.js';
import { Sample } from '../core/audio/Sample.js';

const SYSTEM_SAMPLE_FILES = ['CROWD_BOOING.wav', 'CROWD_CHEERING.wav'];

export class Tracker extends BaseTracker {
	static _nextId = 0;

	constructor(audio) {
		super(audio);
		this.id = Tracker._nextId++;
	}

	load(track) {
		super.load(track);

		const remap = {};
		for (const sample of track.customSamples ?? []) {
			if (sample.data && sample.data.length > 0) {
				const id = this.audio.allocateSampleId();
				remap[track.customSamples.indexOf(sample)] = id;
				this.audio.postMessage({ type: 'sampleData', id, data: sample.data }, [sample.data.buffer]);
			}
		}

		const remapSound = (sound) => {
			if (sound && sound.sample !== null && sound.sample !== undefined && remap[sound.sample] !== undefined) {
				return { ...sound, sample: remap[sound.sample] };
			}
			return sound;
		};

		const data = {
			tempo: track.tempo,
			beatsPerMeasure: track.beatsPerMeasure,
			segments: track.segments.map((bars) =>
				bars.map((channels) =>
					channels.map((events) =>
						events.map((e) => ({
							sound: remapSound(e.sound),
							note: e.note,
							position: e.position,
							duration: e.duration,
							volume: e.volume,
							offset: e.offset,
						}))
					)
				)
			),
		};

		this.audio.postMessage({ type: 'track', id: this.id, data });
	}

	play(segment, segments = 1, loop = false) {
		if (segment === undefined && !this.playing && this.track) {
			this.playing = true;
			this.audio.postMessage({ action: 'resumeTrack', id: this.id });
			return;
		}

		super.play(segment ?? 0, segments, loop);
		this.audio.postMessage({ action: 'playTrack', id: this.id, segment: this.startSegment, segments, loop });
	}

	pause() {
		super.pause();
		this.audio.postMessage({ action: 'pauseTrack', id: this.id });
	}

	stop() {
		super.stop();
		this.audio.postMessage({ action: 'stopTrack', id: this.id });
	}

	render() {
		if (!this.track) {
			return;
		}

		const secondsPerBeat = 60 / this.track.tempo;
		const barDuration = this.track.beatsPerMeasure * secondsPerBeat;

		let totalBars = 0;
		for (let s = this.startSegment; s < this.startSegment + this.segmentCount; s++) {
			totalBars += this.track.segments[s]?.length ?? 0;
		}
		const totalDuration = totalBars * barDuration;
		if (totalDuration <= 0) {
			return;
		}

		this.position += this.audio.system.clock.delta;
		if (this.loop) {
			this.position = this.position % totalDuration;
		} else if (this.position >= totalDuration) {
			this.position = totalDuration;
			this.playing = false;
			return;
		}

		let barIndex = Math.floor(this.position / barDuration);
		const beatPosition = (this.position - barIndex * barDuration) / secondsPerBeat;
		this.beat = Math.floor(beatPosition);

		for (let s = this.startSegment; s < this.startSegment + this.segmentCount; s++) {
			const bars = this.track.segments[s] ?? [];
			if (barIndex < bars.length) {
				this.segment = s;
				this.bar = barIndex;
				return;
			}
			barIndex -= bars.length;
		}
	}
}

export class Audio extends CoreAudio {
	constructor(system) {
		super(system);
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
			Sample.load('/sounds/' + file).then((sample) => {
				this.samples[id] = sample;
				console.log('loaded sample', id, file, sample.data.length, 'frames');
				this.postMessage({ type: 'sampleData', id, data: sample.data }, [sample.data.buffer]);
			}).catch((error) => {
				console.error('failed to load sample', id, file, error);
			});
		});
	}

	playSynth(patch, frequency = null) {
		this.postMessage({ action: 'playSynth', patch, frequency });
	}

	playSynthCustom(waveform = null, frequency, duration = null, attack = null, decay = null, sustain = null, release = null,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = null, lfoAmount = null, lfoSync = null,
		cutoff = null, resonance = null, instrument = null, offset = null, channel = null) {
		this.postMessage({
			action: 'playSynthCustom', waveform, frequency, duration, attack, decay, sustain, release,
			lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, lfoSync, cutoff, resonance, instrument, offset, channel,
		});
	}

	noteOff(channel = null) {
		this.postMessage({ action: 'noteOff', channel });
	}

	playSampleCustom(id, note = null, rate = null, loop = false, duration = null, volume = 1.0,
		lfoWaveform = null, lfoFrequency = null, lfoDestination = LFODestination.NONE, lfoAmount = 1.0, lfoSync = false,
		cutoff = null, resonance = null, offset = null) {
		this.postMessage({
			action: 'playSample', id, note, rate, loop, duration, volume,
			lfoWaveform, lfoFrequency, lfoDestination, lfoAmount, lfoSync, cutoff, resonance, offset,
		});
	}

	loop() {
		const trackers = this.system.game ? this.system.game.trackers : this.system.trackers;
		for (const tracker of trackers) {
			if (tracker.playing) {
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

	play(sound) {
		this.playSampleCustom(sound.sample);
	}
}
