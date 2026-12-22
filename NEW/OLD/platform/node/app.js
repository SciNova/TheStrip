import { kernal } from '../../src/core/kernal.js';

globalThis.GETTIME = () => Number(BigInt.asUintN(32, process.hrtime.bigint() / 1000n));

function setup() {
	kernal.init(0);
}

function loop() {
	kernal.loop();
}

setup();
for (;;)
	loop();
