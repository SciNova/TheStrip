import { chromium } from 'playwright';
import { writeFileSync, readFileSync, existsSync } from 'fs';
import { fileURLToPath } from 'url';
import path from 'path';

const ROOT_DIR = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
const BUILD_DIR = path.join(ROOT_DIR, 'build');
const TITLE = process.argv[2];
const MODE = process.argv[3];
const DURATION_SECONDS = Number(process.argv[4]);
const GAME_NAME = TITLE.split('-')[0].toLowerCase();

const jsonPath = path.join(ROOT_DIR, 'recordings', `${TITLE}.json`);
const { seed: SEED = null, recording: commands = [] } = existsSync(jsonPath)
	? JSON.parse(readFileSync(jsonPath, 'utf8'))
	: {};
console.log('commands loaded:', commands.length);

const FPS = 30;
const SAMPLE_RATE = 48000;
const USE_3D = false;

const browser = await chromium.launch({ args: ['--no-sandbox'] });
const page = await browser.newPage({ viewport: { width: 720, height: 1280 } });
page.on('console', (msg) => console.log('PAGE:', msg.text()));
page.on('pageerror', (err) => console.log('PAGEERROR:', err.message));
await page.goto('http://localhost:5000/node');
await page.waitForFunction('window.app && window.app.console');

await page.evaluate(() => {
	window.__t = 0;
	window.app.console.system.clock.now = () => window.__t;
	window.__audioSamples = [];
	window.consoleRef = window.app.console;
	window.sysRef = window.consoleRef.system;
});

await page.evaluate((SEED) => {
	window.sysRef.seed = SEED;
}, SEED);

await page.evaluate((GAME_NAME) => {
	const [id] = Object.entries(window.app.GAMES).find(([, cls]) => cls.name.toLowerCase() === GAME_NAME);
	window.app.loadGame(Number(id));
}, GAME_NAME);

if (USE_3D) {
	await page.evaluate(() => window.app.toggle3D());
	await page.evaluate(() => {
		const view = window.app.view;
		view.stripGroup.position.set(17.50, 82.50, -204.86);
		view.stripGroup.rotation.set(0.200, -0.160, 0.000);
		view.cameraTheta = 0.000;
		view.cameraPhi = 1.134;
		view.cameraRadius = 320.00;
		view.updateCameraPosition();
	});
}

const frameDt = 1 / FPS;

const renderFrames = async () => {
	const strip = await page.$('#strip');
	let simTime = 0;
	let commandIndex = 0;
	let frameIndex = 0;
	let nextFrameTime = frameDt;

	while (simTime < DURATION_SECONDS) {
		const nextCommandTime = commandIndex < commands.length ? commands[commandIndex][2] : Infinity;
		const nextTime = Math.min(nextFrameTime, nextCommandTime, DURATION_SECONDS);
		const dt = nextTime - simTime;
		if (dt > 0) {
			await page.evaluate((dt) => {
				window.__t += dt;
				window.consoleRef.loop();
			}, dt);
			simTime = nextTime;
		}

		while (commandIndex < commands.length && commands[commandIndex][2] === simTime) {
			const [padId, command] = commands[commandIndex];
			await page.evaluate(({ padId, command }) => {
				window.sysRef.handleCommand(padId, { command });
			}, { padId, command });
			commandIndex++;
		}

		if (simTime === nextFrameTime) {
			await page.evaluate(() => window.app.view.update());
			await strip.screenshot({ path: path.join(BUILD_DIR, `frame-${String(frameIndex).padStart(4, '0')}.png`) });
			frameIndex++;
			nextFrameTime = (frameIndex + 1) * frameDt;
		}
	}

	console.log('frames captured:', frameIndex);
	console.log('state:', await page.evaluate(() => window.sysRef.state));
	console.log('game:', await page.evaluate(() => window.sysRef.game?.constructor.name));
};

const renderAudio = async () => {
	let simTime = 0;
	let commandIndex = 0;
	let nextTick = frameDt;

	while (simTime < DURATION_SECONDS) {
		const nextCommandTime = commandIndex < commands.length ? commands[commandIndex][2] : Infinity;
		const nextTime = Math.min(nextTick, nextCommandTime, DURATION_SECONDS);
		const dt = nextTime - simTime;
		if (dt > 0) {
			await page.evaluate((dt) => {
				window.__t += dt;
				window.consoleRef.loop();
				const n = Math.round(dt * 48000);
				for (let i = 0; i < n; i++) {
					window.__audioSamples.push(window.sysRef.audio.render());
				}
			}, dt);
			simTime = nextTime;
		}

		if (simTime === nextTick) {
			nextTick += frameDt;
		}

		while (commandIndex < commands.length && commands[commandIndex][2] === simTime) {
			const [padId, command] = commands[commandIndex];
			await page.evaluate(({ padId, command }) => {
				window.sysRef.handleCommand(padId, { command });
			}, { padId, command });
			commandIndex++;
		}
	}

	const sampleCount = await page.evaluate(() => window.__audioSamples.length);
	console.log('audio samples:', sampleCount, '=', (sampleCount / SAMPLE_RATE).toFixed(2), 's');

	const CHUNK = 200000;
	const pcm = new Int16Array(sampleCount);
	for (let offset = 0; offset < sampleCount; offset += CHUNK) {
		const chunk = await page.evaluate(({ offset, CHUNK }) => window.__audioSamples.slice(offset, offset + CHUNK), { offset, CHUNK });
		for (let i = 0; i < chunk.length; i++) {
			pcm[offset + i] = Math.max(-32768, Math.min(32767, Math.round(chunk[i] * 32767)));
		}
	}

	const header = Buffer.alloc(44);
	header.write('RIFF', 0);
	header.writeUInt32LE(36 + pcm.length * 2, 4);
	header.write('WAVE', 8);
	header.write('fmt ', 12);
	header.writeUInt32LE(16, 16);
	header.writeUInt16LE(1, 20);
	header.writeUInt16LE(1, 22);
	header.writeUInt32LE(SAMPLE_RATE, 24);
	header.writeUInt32LE(SAMPLE_RATE * 2, 28);
	header.writeUInt16LE(2, 32);
	header.writeUInt16LE(16, 34);
	header.write('data', 36);
	header.writeUInt32LE(pcm.length * 2, 40);
	writeFileSync(path.join(BUILD_DIR, 'audio.wav'), Buffer.concat([header, Buffer.from(pcm.buffer)]));
	console.log('wrote audio.wav');
};

if (MODE === 'frames') {
	await renderFrames();
} else if (MODE === 'audio') {
	await renderAudio();
}

await browser.close();
