import { Application as BrowserApplication } from '../browser/Application.js';

// Node drives the console directly - no requestAnimationFrame, no
// AudioContext/AudioWorkletNode. These four are the only methods on
// Application that touch either, so turning them into no-ops is the
// whole difference: loop() and system.audio.render() are called by hand
// instead, against a clock.now() we advance ourselves.
export class Application extends BrowserApplication {
	startLoop() {}

	stopLoop() {}

	async startAudioLoop() {}

	async stopAudioLoop() {}
}
