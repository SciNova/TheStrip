import { Audio as CoreAudio } from '../../../core/audio/Audio.js';
import { Tracker } from '../../../core/audio/Tracker.js';
import { Clock } from '../../../core/Clock.js';
import { Track } from './Track.js';
import { System } from './System.js';

export class Application extends AudioWorkletProcessor {
	constructor() {
		super();
		this.port.onmessage = this.receive.bind(this);

		this.system = new System();
		this.engine = new CoreAudio(this.system);
		this.engine.sampleRate = sampleRate;
		this.engine.clock = new Clock();
		this.system.audio = this.engine;
		this.engine.active = this.system;

		this._samples = new Float32Array(128);
	}

	send(message, transfer) {
		this.port.postMessage(message, transfer);
	}

	receive(event) {
		try {
			const message = event.data;

			if (message.type === 'sampleData') {
				console.log('received sample data', message.id, message.data.length, 'frames');
				this.engine.data[message.id] = message.data;
				return;
			}

			if (message.type === 'track') {
				const tracker = new Tracker(this.engine);
				tracker.load(Track.deserialize(message.data));
				tracker.id = message.id;
				return;
			}

			if (message.action === 'playTrack') {
				const tracker = this.engine.active.trackers.find((t) => t.id === message.id);
				tracker.play(message.segment, message.segments, message.loop);
				return;
			}

			if (message.action === 'stopTrack') {
				const tracker = this.engine.active.trackers.find((t) => t.id === message.id);
				if (tracker) {
					tracker.stop();
				}
				return;
			}

			if (message.action === 'pauseTrack') {
				const tracker = this.engine.active.trackers.find((t) => t.id === message.id);
				if (tracker) {
					tracker.pause();
				}
				return;
			}

			if (message.action === 'resumeTrack') {
				const tracker = this.engine.active.trackers.find((t) => t.id === message.id);
				if (tracker) {
					tracker.resume();
				}
				return;
			}

			if (message.action === 'pause') {
				this.system.paused = true;
			} else if (message.action === 'unpause') {
				this.system.paused = false;
			} else if (message.action === 'state') {
				this.system.state = message.state;
			} else if (message.action === 'loadGame') {
				this.system.loadGame(message.id);
			} else if (message.action === 'play') {
				this.engine.play(message.sound);
			} else if (message.action === 'playNote') {
				this.engine.playNote(message.note, message.waveform, message.duration, message.attack, message.decay, message.sustain, message.release,
					message.lfoWaveform, message.lfoFrequency, message.lfoDestination, message.lfoAmount,
					message.cutoff, message.resonance, message.channel);
			} else if (message.action === 'playCustom') {
				this.engine.playCustom(message.frequency, message.waveform, message.duration, message.attack, message.decay, message.sustain, message.release,
					message.lfoWaveform, message.lfoFrequency, message.lfoDestination, message.lfoAmount,
					message.cutoff, message.resonance, message.channel);
			} else if (message.action === 'playSample') {
				this.engine.playSample(message.sample, message.note, message.rate, message.loop, message.duration, message.volume,
					message.lfoWaveform, message.lfoFrequency, message.lfoDestination, message.lfoAmount,
					message.cutoff, message.resonance, message.offset, message.channel);
			} else if (message.action === 'noteOff') {
				this.engine.noteOff(message.channel);
			} else if (message.action === 'stop') {
				this.engine.stop();
			}
		} catch (error) {
			console.error('receive error:', error, JSON.stringify(event.data));
		}
	}

	process(inputs, outputs) {
		try {
			this.system.loop();

			const frameCount = (outputs[0] && outputs[0][0]) ? outputs[0][0].length : 0;
			const samples = this._samples;
			for (let i = 0; i < frameCount; i++) {
				samples[i] = this.engine.render();
			}

			for (const output of outputs) {
				for (const channel of output) {
					channel.set(samples.subarray(0, frameCount));
				}
			}
		} catch (error) {
			console.error('process error:', error);
		}

		return true;
	}
}

registerProcessor('audio-processor', Application);
