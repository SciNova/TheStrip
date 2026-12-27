import { Blop } from '../programs/Blop.js';
import { crowd_cheering } from '../build/audio/crowd_cheering.js';
import { crowd_booing } from '../build/audio/crowd_booing.js';

export const blops = [
	// SUCCESS
	new Blop(crowd_cheering),
	// FAILURE
	new Blop(crowd_booing),
	// HIT
	null,
	// MISS
	null,
	// SPAWN
	null,
	// WARNING
	null,
	// SHOOT
	null,
	// EXPLOSION
	null,
	// TICK
	null,
	// CHECKPOINT
	null,
];
