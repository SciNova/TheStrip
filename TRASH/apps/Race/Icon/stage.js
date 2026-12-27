// Stages Race's icon picture and writes the result as icon.rec, in the
// same {seed, resolution, recording} shape as recordings/*.rec: player A
// (pad 0) boosted at a slower cadence than player B (pad 1), each with
// minor random timing fluctuations, until their progress bars reach 1/4
// and 1/3; then each player is nudged, one boost at a time, as close as
// physics allows to the center of their own bar's still-empty half, and a
// POWER_SHORT_PRESS is appended at the exact settled frame.
//
// Run with: node apps/Race/Icon/stage.js

import { System, SystemState } from '../../../core/System.js';
import { Audio } from '../../../core/audio/Audio.js';
import { Command } from '../../../core/Command.js';
import { Race } from '../Race.js';
import { writeFileSync } from 'fs';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';

const RESOLUTION = 60;
const SEED = 1;
const DT = 1 / 60;

const PLAYERS = [
	{ pad: 0, target: 1 / 4, cadence: 0.45, jitter: 0.08 },
	{ pad: 1, target: 1 / 3, cadence: 0.28, jitter: 0.08 },
];

const SETTLE_SPEED_EPSILON = 0.02;
const MAX_SETTLE_TICKS = 120;
const MAX_NUDGES = 20;

function makeSystem() {
	const system = new System(RESOLUTION, SEED);
	system.audio = new Audio(system);
	system.state = SystemState.GAME;
	system.game = new Race(system);
	system.game.playLevel();
	return system;
}

function tick(system) {
	system.clock.delta = DT;
	system.loop();
}

function settle(system, player) {
	for (let i = 0; i < MAX_SETTLE_TICKS && Math.abs(player.speed) > SETTLE_SPEED_EPSILON; i++) {
		tick(system);
	}
}

function playerOf(game, pad) {
	return pad === 0 ? game.playerA : game.playerB;
}

function barOf(game, pad) {
	return pad === 0 ? game.progressBarA : game.progressBarB;
}

// Absolute pixel position of the center of the still-unfilled half of a
// player's own progress bar - the empty space we want the player parked in.
function emptyCenter(game, pad) {
	const half = Math.floor(game.resolution / 2);
	const bar = barOf(game, pad);
	const filled = Math.round(bar.value * half);
	if (pad === 0) {
		return (filled + (half - 1)) / 2;
	}
	const resolution = game.resolution;
	return (half + (resolution - filled - 1)) / 2;
}

function cloneState(player) {
	return { location: player.location, speed: player.speed, trailSpeed: player.trailSpeed, reverse: player.reverse, travel: player.travel, lap: player.lap };
}

function restoreState(player, state) {
	Object.assign(player, state);
}

function stage() {
	const system = makeSystem();
	const recording = [];

	function press(pad, command) {
		recording.push([pad, command, Math.round(system.game.time * 1000) / 1000]);
		system.game.handleInput(pad, command);
	}

	while (system.game.raceState !== 'PLAYING') {
		tick(system);
	}

	let seed = 12345;
	function rnd() {
		seed |= 0;
		seed = (seed + 0x6D2B79F5) | 0;
		let t = Math.imul(seed ^ (seed >>> 15), 1 | seed);
		t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
		return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
	}

	const next = PLAYERS.map(() => 0.3);

	// Phase 1: boost each player at its own cadence, with minor random
	// fluctuations, until its bar reaches its target progress.
	while (PLAYERS.some((p, i) => barOf(system.game, p.pad).value < p.target)) {
		PLAYERS.forEach((p, i) => {
			if (barOf(system.game, p.pad).value >= p.target) {
				return;
			}
			if (system.game.time >= next[i]) {
				press(p.pad, Command.FIRE_PRESS);
				next[i] = system.game.time + p.cadence + (rnd() - 0.5) * p.jitter;
			}
		});
		tick(system);
		if (system.game.time > 60) {
			throw new Error('staging did not converge');
		}
	}

	// Phase 2: nudge each player, one boost at a time, as close as physics
	// allows to the center of its own bar's empty half.
	for (const p of PLAYERS) {
		const player = playerOf(system.game, p.pad);
		for (let i = 0; i < MAX_NUDGES; i++) {
			settle(system, player);
			const before = Math.abs(player.location - emptyCenter(system.game, p.pad));

			const snapshot = cloneState(player);
			press(p.pad, Command.FIRE_PRESS);
			settle(system, player);
			const after = Math.abs(player.location - emptyCenter(system.game, p.pad));

			if (after < before) {
				continue;
			}
			restoreState(player, snapshot);
			recording.pop();
			break;
		}
	}

	settle(system, system.game.playerA);
	settle(system, system.game.playerB);

	recording.push([0, Command.POWER_SHORT_PRESS, Math.round(system.game.time * 1000) / 1000]);

	return { seed: SEED, resolution: RESOLUTION, recording };
}

const result = stage();
const outPath = join(dirname(fileURLToPath(import.meta.url)), 'icon.rec');
writeFileSync(outPath, JSON.stringify(result, null, 1) + '\n');
console.log('wrote', outPath, '-', result.recording.length, 'commands');
