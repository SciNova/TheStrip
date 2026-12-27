import { Audio } from './Audio.js';

export class Tracker {
	constructor(audio) {
		this.audio = audio;
		this.channel = null;
		this.track = null;
		this.channelCount = 0;
		this.playing = false;
		this.paused = false;
		this.startSegment = 0;
		this.segmentCount = 1;
		this.loop = false;
		this.position = 0.0;
		this.segment = 0;
		this.bar = 0;
		this.beat = 0;
		this.active = [];
	}

	load(track) {
		if (this.track) {
			this.unload();
		}
		this.track = track;
		this.channelCount = track.segments[0]?.[0]?.length ?? 0;
		this.active = new Array(this.channelCount).fill(null);
		this.add();

		for (const bars of track.segments) {
			for (const bar of bars) {
				for (const channelEvents of bar) {
					for (const event of channelEvents) {
						event.tracker = this;
					}
				}
			}
		}
	}

	unload() {
		this.remove();
		this.track = null;
		this.channelCount = 0;
		this.active = [];
		this.playing = false;
	}

	add() {
		return this.audio.addTracker(this);
	}

	remove() {
		this.audio.removeTracker(this);
	}

	play(segment = 0, segments = 1, loop = false) {
		this.startSegment = segment;
		this.segmentCount = segments;
		this.loop = loop;
		this.playing = true;
		this.paused = false;
		this.position = 0.0;
		this.timestamp = this.audio.timestamp;
		this.segment = segment;
		this.bar = 0;
		this.beat = 0;
		this.active.fill(null);
	}

	pause() {
		this.paused = true;
	}

	resume() {
		this.paused = false;
	}

	stop() {
		this.playing = false;
		this.position = 0.0;
		this.active.fill(null);
	}

	render() {
		const secondsPerBeat = 60 / this.track.tempo;
		const barDuration = this.track.beatsPerMeasure * secondsPerBeat;

		let totalBars = 0;
		for (let s = this.startSegment; s < this.startSegment + this.segmentCount; s++) {
			totalBars += this.track.segments[s]?.length ?? 0;
		}
		const totalDuration = totalBars * barDuration;

		this.position += 1 / this.audio.sampleRate;

		if (totalDuration <= 0 || (!this.loop && this.position >= totalDuration)) {
			this.stop();
			return;
		}
		if (this.loop && this.position >= totalDuration) {
			this.position -= totalDuration;
			this.active.fill(null);
		}

		let barIndex = Math.floor(this.position / barDuration);
		const beatPosition = (this.position - barIndex * barDuration) / secondsPerBeat;
		this.beat = Math.floor(beatPosition);

		let bar = null;
		for (let s = this.startSegment; s < this.startSegment + this.segmentCount; s++) {
			const bars = this.track.segments[s] ?? [];
			if (barIndex < bars.length) {
				this.segment = s;
				this.bar = barIndex;
				bar = bars[barIndex];
				break;
			}
			barIndex -= bars.length;
		}

		for (let c = 0; c < this.channelCount; c++) {
			const events = bar?.[c] ?? [];
			let candidate = null;
			for (const event of events) {
				if (event.position <= beatPosition && (candidate === null || event.position > candidate.position)) {
					candidate = event;
				}
			}
			if (candidate !== null) {
				this.active[c] = candidate;
			}
			this.audio.channels[Audio.CHANNELS - 1 - (this.channel + c)] = this.active[c] ? this.active[c].render() : 0.0;
		}
	}
}
