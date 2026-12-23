import { kernal } from '../../kernal/js/kernal.js';
import { MoodLight } from '../../programs/MoodLight/MoodLight.js';

globalThis.GETTIME = () => Number(process.hrtime.bigint() / 1000n) >>> 0;
globalThis.RANDOM = () => Math.random();
globalThis.SEED = () => {};
globalThis.RENDER = () => {};

function programInit() {
	kernal.program = new MoodLight();
	kernal.program.create = programInit;
	kernal.program.pixels = kernal.pixels;
}

programInit();
kernal.init();

for (;;) {
	kernal.loop();
}
