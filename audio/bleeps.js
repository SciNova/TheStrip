import { Bleep, LFODestination } from '../programs/Bleep.js';
import { WaveformType } from '../kernal/js/vco.js';

export const bleeps = [
	// SUCCESS
	new Bleep(WaveformType.SQUARE, 660, 0.4, { attack: 0, decay: 0, sustain: 1, release: 100000, duration: 400000 }, {}, { waveform: WaveformType.SAWTOOTH, frequency: 2, destination: LFODestination.PITCH, amount: 0.5 }),
	// FAILURE
	new Bleep(WaveformType.SQUARE, 220, 0.4, { attack: 0, decay: 0, sustain: 1, release: 150000, duration: 600000 }, {}, { waveform: WaveformType.WASTOOTH, frequency: 1.3, destination: LFODestination.PITCH, amount: 0.5 }),
	// HIT
	new Bleep(WaveformType.SQUARE, 1200, 0.4, { attack: 0, decay: 60000, sustain: 0, release: 0, duration: 60000 }),
	// MISS
	new Bleep(WaveformType.SQUARE, 160, 0.4, { attack: 0, decay: 0, sustain: 1, release: 20000, duration: 120000 }),
	// SPAWN
	new Bleep(WaveformType.SINUS, 1800, 0.4, { attack: 0, decay: 60000, sustain: 0, release: 20000, duration: 80000 }, {}, { waveform: WaveformType.SAWTOOTH, frequency: 12, destination: LFODestination.PITCH, amount: 0.7 }),
	// WARNING
	new Bleep(WaveformType.SQUARE, 150, 0.3, { attack: 0, decay: 50000, sustain: 0.8, release: 50000, duration: 400000 }, {}, { waveform: WaveformType.SQUARE, frequency: 30, destination: LFODestination.VOLUME, amount: 0.8 }),
	// SHOOT
	new Bleep(WaveformType.SAWTOOTH, 1200, 0.4, { attack: 0, decay: 50000, sustain: 0.3, release: 30000, duration: 100000 }, {}, { waveform: WaveformType.WASTOOTH, frequency: 8, destination: LFODestination.PITCH, amount: 0.9 }),
	// EXPLOSION
	new Bleep(WaveformType.NOISE, 7000, 0.6, { attack: 0, decay: 700000, sustain: 0, release: 150000, duration: 900000 }, { cutoff: 1200, resonance: 0.3 }, { waveform: WaveformType.WASTOOTH, frequency: 1.1, destination: LFODestination.CUTOFF, amount: 1 }),
	// TICK
	new Bleep(WaveformType.NOISE, 7000, 0.4, { attack: 0, decay: 10000, sustain: 0, release: 0, duration: 15000 }),
	// CHECKPOINT
	new Bleep(WaveformType.SINUS, 1700, 0.4, { attack: 0, decay: 300000, sustain: 0, release: 20000, duration: 300000 }),
];
