import { kernal } from '../../../src/core/kernal.js';

globalThis.GETTIME = () => Math.round(currentTime * 1000000) >>> 0;

class MainWorklet extends AudioWorkletProcessor {
	constructor() {
		super();
		kernal.init(0);
	}

	process() {
		kernal.loop();
		return true;
	}
}

registerProcessor('main-worklet', MainWorklet);
