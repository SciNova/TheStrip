import { Kernal } from '../kernal.js';

globalThis.GETTIME = () => Number(BigInt.asUintN(32, process.hrtime.bigint() / 1000n));

Kernal.init();
for (;;)
	Kernal.loop();
