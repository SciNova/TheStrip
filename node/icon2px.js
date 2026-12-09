// Replays a game's Icon/icon.rec recording (seed, resolution, [pad,
// command, time] triples, as produced by that game's Icon/stage.js and
// terminated with a POWER_SHORT_PRESS at the exact frame to capture) through
// the real engine, headless, and writes the strip's pixels at that frame as
// Icon/icon.px - a raw RGB dump, 3 bytes per pixel, same format read by
// python/px2svg.py.
//
// Run with: node node/icon2px.js <GameName>
// (resolves apps/<GameName>/<GameName>.js, falling back to
// drafts/<GameName>/<GameName>.js, same lookup every game import already
// uses by convention)

import { readFileSync, writeFileSync, existsSync } from 'fs';
import { fileURLToPath } from 'url';
import { dirname, join } from 'path';
import { System, SystemState } from '../core/System.js';
import { Audio } from '../core/audio/Audio.js';

const DT = 1 / 60;
const MAX_TICKS = 60 * 60 * 5; // 5 minutes of sim time, as a safety cap

async function loadGameClass(name) {
	for (const base of ['apps', 'drafts']) {
		const dir = join(dirname(fileURLToPath(import.meta.url)), '..', base, name);
		const file = join(dir, `${name}.js`);
		if (existsSync(file)) {
			const module = await import(file);
			return { GameClass: module[name], dir };
		}
	}
	throw new Error(`no ${name}.js found under apps/${name}/ or drafts/${name}/`);
}

function replay(GameClass, recordingData) {
	const system = new System(recordingData.resolution, recordingData.seed);
	system.audio = new Audio(system);
	system.state = SystemState.GAME;
	system.game = new GameClass(system);
	system.game.playLevel();

	const recording = recordingData.recording;
	let next = 0;
	let ticks = 0;

	while (system.state !== SystemState.OFF) {
		while (next < recording.length && recording[next][2] <= system.game.time) {
			const [pad, command] = recording[next];
			system.handleCommand(pad, command);
			next++;
		}
		system.clock.delta = DT;
		system.loop();
		ticks++;
		if (ticks > MAX_TICKS) {
			throw new Error('recording never reached a POWER_SHORT_PRESS');
		}
	}

	return system.strip.pixels;
}

function writePx(pixels, path) {
	const buffer = Buffer.alloc(pixels.length * 3);
	for (let i = 0; i < pixels.length; i++) {
		const color = pixels[i] ?? 0;
		buffer[i * 3] = (color >> 16) & 0xFF;
		buffer[i * 3 + 1] = (color >> 8) & 0xFF;
		buffer[i * 3 + 2] = color & 0xFF;
	}
	writeFileSync(path, buffer);
}

async function main() {
	const name = process.argv[2];
	if (!name) {
		console.error('usage: node node/icon2px.js <GameName>');
		process.exit(1);
	}

	const { GameClass, dir } = await loadGameClass(name);
	const iconDir = join(dir, 'Icon');
	const recordingData = JSON.parse(readFileSync(join(iconDir, 'icon.rec'), 'utf8'));

	const pixels = replay(GameClass, recordingData);
	const outPath = join(iconDir, 'icon.px');
	writePx(pixels, outPath);
	console.log('wrote', outPath, '-', pixels.length, 'pixels');
}

main();
