import { Application as CoreApplication } from '../core/Application.js';
import { WiredConsole as CoreWiredConsole } from '../core/WiredConsole.js';
import { StripView } from '../browser/StripView.js';
import { StripView3D } from '../browser/StripView3D.js';

class WiredConsole extends CoreWiredConsole {
	constructor(resolution) {
		super(resolution);
		this.system.load = (path) => fetch(path).then((response) => response.arrayBuffer());
		this.system.clock.now = () => performance.now() / 1000;
	}
}

// Node/Playwright entry point: builds the console straight from core/, with
// no WiredConsoleView and no browser/Audio.js anywhere in the graph - so
// system.audio stays the real core/audio/Audio.js engine (WiredConsole
// already wires that up itself), not the browser's postMessage-forwarding
// stand-in. StripView/StripView3D are reused as-is since they're pure
// rendering (pixels -> DOM), not platform-specific behavior.
export class Application extends CoreApplication {
	constructor() {
		super();
		this.console = null;
		this.view = null;
		this.stripContainer = null;
		this.is3D = false;
		this.composeMode = false;
	}

	setup(resolution) {
		this.console = new WiredConsole(resolution);
		this.console.system.GAMES = this.GAMES;
	}

	setStripContainer(container) {
		this.stripContainer = container;
		this.view = new StripView(container, this.console.system);
		this.is3D = false;
	}

	toggle3D() {
		if (!this.stripContainer) {
			return;
		}
		if (this.view) {
			this.view.cleanup();
		}
		this.is3D = !this.is3D;
		this.view = this.is3D
			? new StripView3D(this.stripContainer, this.console.system, () => this.composeMode)
			: new StripView(this.stripContainer, this.console.system);
	}

	loadGame(gameId) {
		this.console.system.loadGame(gameId);
	}

	loop() {
		this.console.loop();
		if (this.view) {
			this.view.update();
		}
	}
}
