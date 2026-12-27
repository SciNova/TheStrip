import { Kernal } from '../kernal.js';

globalThis.GETTIME = () => Math.floor(performance.now() * 1000) >>> 0;

function setup() {
	Kernal.init();
	requestAnimationFrame(loop);
}

function loop() {
	Kernal.loop();
	console.log(Kernal.time);
	requestAnimationFrame(loop);
}

document.addEventListener('DOMContentLoaded', setup);
