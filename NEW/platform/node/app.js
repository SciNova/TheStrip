import { kernal } from '../../kernal/js/kernal.js';
import { application } from '../../kernal/js/application.js';
import { MoodLight } from '../../apps/MoodLight/MoodLight.js';

globalThis.GETTIME = () => Number(process.hrtime.bigint() / 1000n) >>> 0;
globalThis.RANDOM = () => Math.random();
globalThis.SEED = () => {};
globalThis.RENDER = () => {};

let game = null;

function appInit() {
	game = new MoodLight();
	game.pixels = kernal.pixels;
}

function appLoop() {
	game.time = application.time;
	game.delta = application.delta;
	game.loop();
}

function appCommand(command) {
	game.command(command);
}

application.init = appInit;
application.loop = appLoop;
application.command = appCommand;

kernal.init();

for (;;) {
	kernal.loop();
}
