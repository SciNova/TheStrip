import { kernal } from '../../kernal/js/kernal.js';
import { application } from '../../kernal/js/application.js';
import { MoodLight } from '../../apps/MoodLight/MoodLight.js';
import { View } from './view.js';

globalThis.GETTIME = () => Math.floor(performance.now() * 1000) >>> 0;
globalThis.RANDOM = () => Math.random();
globalThis.SEED = () => {};
globalThis.RENDER = () => {};

let game = null;
let view;

function appInit() {
	game = new MoodLight();
	game.pixels = kernal.pixels;
}

function appLoop() {
	game.time = application.time;
	game.delta = application.delta;
	game.loop();
}

async function setup() {
	application.init = appInit;
	application.loop = appLoop;
	application.command = (command) => game.command(command);
	view = new View(kernal, application, document.getElementById('debug'), document.getElementById('strip'), () => game);
	kernal.init();
	requestAnimationFrame(loop);

	const ctx = new AudioContext();
	await ctx.audioWorklet.addModule('/platform/browser/worklet/app.js');
	const node = new AudioWorkletNode(ctx, 'main-worklet');
	node.connect(ctx.destination);
	ctx.resume();
}

function loop() {
	view.loop();
	kernal.loop();
	view.render();
	requestAnimationFrame(loop);
}

document.addEventListener('DOMContentLoaded', setup);
