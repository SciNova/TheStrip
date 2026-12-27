import { kernal } from '../../../kernal/js/kernal.js';

globalThis.GETTIME = () => Math.round(currentTime * 1000000) >>> 0;
globalThis.RANDOM = () => Math.random();
globalThis.RENDER = () => {};

class MainWorklet extends AudioWorkletProcessor {
	constructor() {
		super();
		kernal.init();
	}

	process() {
		kernal.loop();
		return true;
	}
}

registerProcessor('main-worklet', MainWorklet);
