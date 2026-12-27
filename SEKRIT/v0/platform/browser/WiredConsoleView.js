import { WiredConsole as CoreWiredConsole } from '../../core/WiredConsole.js';
import { System } from '../../core/System.js';
import { Button } from '../../core/Button.js';
import { Command } from '../../core/Command.js';
import { Audio } from './Audio.js';
import { Clock } from '../../core/Clock.js';
import { StripView } from './StripView.js';
import { StripView3D } from './StripView3D.js';
import { WiredPadView } from './WiredPadView.js';

class WiredConsole extends CoreWiredConsole {
	constructor(resolution, settings = null) {
		super(resolution, settings);
		this.system.load = (path) => fetch(path).then((response) => response.arrayBuffer());
		this.system.clock = new Clock();
		this.system.audio = new Audio(this.system);
		this.system.loop = function () {
			System.prototype.loop.call(this);
			this.clock.updateTime(performance.now() / 1000);
			const now = new Date();
			this.time = now.getHours() * 3600 + now.getMinutes() * 60 + now.getSeconds() + now.getMilliseconds() / 1000;
			this.date = Math.floor(now.getTime() / 86400000);
		};
		this.system.pause = function () {
			System.prototype.pause.call(this);
			this.audio.postMessage({ action: 'pause' });
		};
		this.system.unpause = function () {
			System.prototype.unpause.call(this);
			this.audio.postMessage({ action: 'unpause' });
		};
		this.system.loadGame = function (gameId) {
			this.audio.postMessage({ action: 'loadGame', id: gameId });
			System.prototype.loadGame.call(this, gameId);
		};
		this.system.unload = function () {
			System.prototype.unload.call(this);
			this.audio.postMessage({ action: 'loadGame', id: null });
		};
		let state = this.system.state;
		Object.defineProperty(this.system, 'state', {
			get() {
				return state;
			},
			set(value) {
				state = value;
				this.audio.postMessage({ action: 'state', state: value });
			},
		});
	}
}

class WiredConsoleView {
	// Only the view repaint is capped below the display's refresh rate -
	// poll/loop still run every tick. Repainting (the 3D view especially,
	// a full WebGL scene) competes with the browser's own audio engine
	// for the same CPU/GPU, and repainting less often leaves it more room.
	static VIEW_UPDATE_INTERVAL = 1 / 15;

	constructor(resolution, settings = null) {
		this.console = new WiredConsole(resolution, settings);

		const padColumns = document.querySelectorAll('.padColumn');
		this.padViews = [
			new WiredPadView(padColumns[0], this.console.pads[0]),
			new WiredPadView(padColumns[1], this.console.pads[1]),
		];

		this.stripContainer = null;
		this.view = null;
		this.is3D = false;
		this.composeMode = false;
		this.timestamp = 0;
		this.recording = null;
		this.panelHandlerControllers = [null, null];
		this.registerHandlers();
	}

	startRecording() {
		this.recording = [];
	}

	stopRecording() {
		const recording = this.recording;
		this.recording = null;
		return recording;
	}

	setButton(padId, button, down) {
		this.console.inputs[padId][button] = down;
		if (this.recording) {
			this.recording.push({ padId, button, down, timestamp: this.console.system.clock.time });
		}
	}

	registerHandlers() {
		this._boundHandleKeyDown = this.handleKeyDown.bind(this);
		this._boundHandleKeyUp = this.handleKeyUp.bind(this);
		document.addEventListener('keydown', this._boundHandleKeyDown);
		document.addEventListener('keyup', this._boundHandleKeyUp);

		this.attachSystemHandlers(0);
		this.attachSystemHandlers(1);
	}

	deregisterHandlers() {
		document.removeEventListener('keydown', this._boundHandleKeyDown);
		document.removeEventListener('keyup', this._boundHandleKeyUp);
	}

	attachSystemHandlers(index) {
		const padView = this.padViews[index];
		const padId = padView.pad.id;
		const elements = padView.container.querySelectorAll('[data-sys]');
		const buttons = [Button.POWER, Button.BT, Button.MENU, Button.PREV, Button.NEXT, Button.PAUSE];

		for (let i = 0; i < elements.length; i++) {
			const el = elements[i];
			const button = buttons[i];
			el.addEventListener('mousedown', () => this.setButton(padId, button, true));
			el.addEventListener('mouseup', () => this.setButton(padId, button, false));
			el.addEventListener('touchstart', (e) => { e.preventDefault(); this.setButton(padId, button, true); });
			el.addEventListener('touchend', (e) => { e.preventDefault(); this.setButton(padId, button, false); });
		}
	}

	detachPanelHandlers(index) {
		if (this.panelHandlerControllers[index]) {
			this.panelHandlerControllers[index].abort();
			this.panelHandlerControllers[index] = null;
		}
	}

	attachPanelHandlers(index) {
		const padView = this.padViews[index];
		if (!padView.panel) {
			return;
		}
		const padId = padView.pad.id;
		const panelDiv = padView.container.querySelector('div:not(.systemRow)');
		const elements = panelDiv.querySelectorAll('[data-code]');
		const controller = new AbortController();
		const signal = controller.signal;
		this.panelHandlerControllers[index] = controller;

		for (let i = 0; i < elements.length; i++) {
			const el = elements[i];
			const command = padView.panel.pressCommands[i];

			let button;
			if (command === Command.A_PRESS) {
				button = Button.A;
			} else if (command === Command.B_PRESS) {
				button = Button.B;
			} else if (command === Command.C_PRESS) {
				button = Button.C;
			} else if (command === Command.D_PRESS) {
				button = Button.D;
			} else if (command === Command.FIRE_PRESS) {
				button = Button.FIRE;
			} else if (command === Command.FIRE2_PRESS) {
				button = Button.FIRE2;
			} else if (command === Command.UP_PRESS) {
				button = Button.UP;
			} else if (command === Command.DOWN_PRESS) {
				button = Button.DOWN;
			} else if (command === Command.LEFT_PRESS) {
				button = Button.LEFT;
			} else if (command === Command.RIGHT_PRESS) {
				button = Button.RIGHT;
			}

			el.addEventListener('mousedown', () => this.setButton(padId, button, true), { signal });
			el.addEventListener('mouseup', () => this.setButton(padId, button, false), { signal });
			el.addEventListener('touchstart', (e) => { e.preventDefault(); this.setButton(padId, button, true); }, { signal });
			el.addEventListener('touchend', (e) => { e.preventDefault(); this.setButton(padId, button, false); }, { signal });
		}
	}

	setStripContainer(container) {
		this.stripContainer = container;
		this.view = new StripView(container, this.console.system);
		this.is3D = false;
	}

	updateView() {
		const now = this.console.system.clock.time;
		if (now - this.timestamp < WiredConsoleView.VIEW_UPDATE_INTERVAL) {
			return;
		}
		this.timestamp = now;
		if (this.view)
			this.view.update();
	}

	handleKeyDown(e) {
		if (e.key === '+' || e.key === '-') {
			const index = e.ctrlKey ? 1 : 0;
			if (e.ctrlKey)
				e.preventDefault();
			if (e.key === '+')
				this.nextPanel(index);
			else
				this.prevPanel(index);
		}
		if (e.key.toLowerCase() === 'v')
			this.toggle3D();
		if (e.key.toLowerCase() === 'c')
			this.composeMode = !this.composeMode;
		if (e.key === 'F11')
			this.toggleFullscreen();

		const homeId = this.console.pads[0].id;
		const guestId = this.console.pads[1].id;
		const systemTargetId = e.shiftKey ? guestId : homeId;

		if (e.key.toLowerCase() === 'p') this.setButton(systemTargetId, Button.POWER, true);
		if (e.key.toLowerCase() === 'm') this.setButton(systemTargetId, Button.MENU, true);
		if (e.key === '[') this.setButton(systemTargetId, Button.PREV, true);
		if (e.key === ']') this.setButton(systemTargetId, Button.NEXT, true);
		if (e.key === ' ') this.setButton(systemTargetId, Button.PAUSE, true);
		if (e.key.toLowerCase() === 'b') this.setButton(systemTargetId, Button.BT, true);

		if (e.key === '1') this.setButton(homeId, Button.A, true);
		if (e.key === '2') this.setButton(homeId, Button.B, true);
		if (e.key === '3') this.setButton(homeId, Button.C, true);
		if (e.key === '4') this.setButton(homeId, Button.D, true);
		if (e.key === '5' || e.key === 'Enter') this.setButton(homeId, Button.FIRE, true);
		if (e.key === '6') this.setButton(homeId, Button.FIRE2, true);

		if (!(this.is3D && this.composeMode)) {
			if (e.key === 'ArrowUp') { this.setButton(homeId, Button.UP, true); e.preventDefault(); }
			if (e.key === 'ArrowDown') { this.setButton(homeId, Button.DOWN, true); e.preventDefault(); }
			if (e.key === 'ArrowLeft') { this.setButton(homeId, Button.LEFT, true); this.setButton(systemTargetId, Button.PREV, true); e.preventDefault(); }
			if (e.key === 'ArrowRight') { this.setButton(homeId, Button.RIGHT, true); this.setButton(systemTargetId, Button.NEXT, true); e.preventDefault(); }
		}

		if (e.key === '7') this.setButton(guestId, Button.A, true);
		if (e.key === '8') this.setButton(guestId, Button.B, true);
		if (e.key === '9') this.setButton(guestId, Button.C, true);
		if (e.key === '0') this.setButton(guestId, Button.D, true);
	}

	handleKeyUp(e) {
		const homeId = this.console.pads[0].id;
		const guestId = this.console.pads[1].id;
		const systemTargetId = e.shiftKey ? guestId : homeId;

		if (e.key.toLowerCase() === 'p') this.setButton(systemTargetId, Button.POWER, false);
		if (e.key.toLowerCase() === 'm') this.setButton(systemTargetId, Button.MENU, false);
		if (e.key === '[') this.setButton(systemTargetId, Button.PREV, false);
		if (e.key === ']') this.setButton(systemTargetId, Button.NEXT, false);
		if (e.key === ' ') this.setButton(systemTargetId, Button.PAUSE, false);
		if (e.key.toLowerCase() === 'b') this.setButton(systemTargetId, Button.BT, false);

		if (e.key === '1') this.setButton(homeId, Button.A, false);
		if (e.key === '2') this.setButton(homeId, Button.B, false);
		if (e.key === '3') this.setButton(homeId, Button.C, false);
		if (e.key === '4') this.setButton(homeId, Button.D, false);
		if (e.key === '5' || e.key === 'Enter') this.setButton(homeId, Button.FIRE, false);
		if (e.key === '6') this.setButton(homeId, Button.FIRE2, false);

		if (!(this.is3D && this.composeMode)) {
			if (e.key === 'ArrowUp') { this.setButton(homeId, Button.UP, false); e.preventDefault(); }
			if (e.key === 'ArrowDown') { this.setButton(homeId, Button.DOWN, false); e.preventDefault(); }
			if (e.key === 'ArrowLeft') { this.setButton(homeId, Button.LEFT, false); this.setButton(systemTargetId, Button.PREV, false); e.preventDefault(); }
			if (e.key === 'ArrowRight') { this.setButton(homeId, Button.RIGHT, false); this.setButton(systemTargetId, Button.NEXT, false); e.preventDefault(); }
		}

		if (e.key === '7') this.setButton(guestId, Button.A, false);
		if (e.key === '8') this.setButton(guestId, Button.B, false);
		if (e.key === '9') this.setButton(guestId, Button.C, false);
		if (e.key === '0') this.setButton(guestId, Button.D, false);
	}

	async renderPad(index) {
		this.detachPanelHandlers(index);
		await this.padViews[index].render();
		this.attachPanelHandlers(index);
	}

	async nextPanel(index) {
		this.detachPanelHandlers(index);
		this.padViews[index].nextPanel();
		await this.padViews[index].render();
		this.attachPanelHandlers(index);
	}

	async prevPanel(index) {
		this.detachPanelHandlers(index);
		this.padViews[index].prevPanel();
		await this.padViews[index].render();
		this.attachPanelHandlers(index);
	}

	toggle3D() {
		if (!this.stripContainer)
			return;

		if (this.view)
			this.view.cleanup();

		this.is3D = !this.is3D;
		this.view = this.is3D
			? new StripView3D(this.stripContainer, this.console.system, () => this.composeMode)
			: new StripView(this.stripContainer, this.console.system);
	}

	toggleFullscreen() {
		if (!document.fullscreenElement)
			document.documentElement.requestFullscreen();
		else
			document.exitFullscreen();
	}
}

export { WiredConsoleView, StripView, StripView3D };
