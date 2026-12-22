import { kernal } from '../../src/core/kernal.js';
import { application } from '../../src/core/application.js';
import { View } from './view.js';

globalThis.GETTIME = () => Math.floor(performance.now() * 1000) >>> 0;

let view;

async function setup() {
	view = new View(kernal, application, document.getElementById('debug'), document.getElementById('strip'));
	kernal.init(0);
	requestAnimationFrame(loop);

	const ctx = new AudioContext();
	await ctx.audioWorklet.addModule('/platform/browser/worklet/app.js');
	const node = new AudioWorkletNode(ctx, 'main-worklet');
	node.connect(ctx.destination);
	ctx.resume();
}

function loop() {
	kernal.loop();
	view.loop();
	view.render();
	requestAnimationFrame(loop);
}

document.addEventListener('DOMContentLoaded', setup);
