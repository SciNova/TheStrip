// Stages Simon3's icon picture and writes the result as icon.rec, in the
// same {seed, resolution, recording} shape as recordings/*.rec: no input is
// needed at all - the first level's PROGRESS and PLAYBACK stages run on
// their own, and a POWER_SHORT_PRESS is appended the moment the game reaches
// the INPUT stage, waiting on the player with just the background colors
// showing.
//
// Run with: node apps/Simon3/Icon/stage.js

import { System, SystemState } from '../../../core/System.js';
import { Audio } from '../../../core/audio/Audio.js';
import { Command } from '../../../core/Command.js';
import { Simon3 } from '../Simon3.js';
import { writeFileSync } from 'fs';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';

const RESOLUTION = 60;
const SEED = 1;
const DT = 1 / 60;

function makeSystem() {
	const system = new System(RESOLUTION, SEED);
	system.audio = new Audio(system);
	system.state = SystemState.GAME;
	system.game = new Simon3(system);
	system.game.playLevel();
	return system;
}

function tick(system) {
	system.clock.delta = DT;
	system.loop();
}

function stage() {
	const system = makeSystem();
	const recording = [];

	while (system.game.stage !== 'INPUT') {
		tick(system);
	}

	recording.push([0, Command.POWER_SHORT_PRESS, Math.round(system.game.time * 1000) / 1000]);

	return { seed: SEED, resolution: RESOLUTION, recording };
}

const result = stage();
const outPath = join(dirname(fileURLToPath(import.meta.url)), 'icon.rec');
writeFileSync(outPath, JSON.stringify(result, null, 1) + '\n');
console.log('wrote', outPath, '-', result.recording.length, 'commands');
