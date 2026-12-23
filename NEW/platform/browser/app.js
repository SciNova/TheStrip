import { kernal } from '../../kernal/js/kernal.js';
import { MoodLight } from '../../programs/MoodLight/MoodLight.js';
import { View } from './view.js';

globalThis.GETTIME = () => Math.floor(performance.now() * 1000) >>> 0;
globalThis.RANDOM = () => Math.random();
globalThis.SEED = () => {};
globalThis.RENDER = () => {};

let view;

function programInit() {
	kernal.program = new MoodLight();
	kernal.program.create = programInit;
	kernal.program.pixels = kernal.pixels;
}

async function setup() {
	programInit();
	view = new View(kernal, document.getElementById('debug'), document.getElementById('strip'));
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
