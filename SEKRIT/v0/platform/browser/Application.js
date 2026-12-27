import { Application as CoreApplication } from '../../core/Application.js';
import { WiredConsoleView, StripView3D } from './WiredConsoleView.js';
import { SystemState } from '../../core/System.js';
import { Sample } from '../../core/audio/Sample.js';
import { Recorder } from '../../core/Recorder.js';
import { Library } from '../../../var/v0/Library.js';
import { Settings } from './Settings.js';

export class Application extends CoreApplication {
	constructor() {
		super();
		this.consoleView = null;
		this.lastLoggedLineCount = -1;
		this.context = null;
		this.node = null;
	}

	send(message, transfer) {
		if (!this.node) {
			return;
		}
		this.node.port.postMessage(message, transfer);
	}

	receive(event) {
	}

	async setup(resolution) {
		if (this.consoleView) {
			if (this.consoleView.console.system.state !== SystemState.OFF) {
				return;
			}
			this.consoleView.console.system.setResolution(resolution);
			this.consoleView.setStripContainer(document.getElementById('strip'));
			return;
		}

		const settings = new Settings(Library);
		await settings.load();
		this.consoleView = new WiredConsoleView(resolution, settings);
		this.consoleView.console.system.GAMES = this.GAMES;

		// Audio only ever turns on in response to a real Power button
		// press (System.handleCommand's POWER_SHORT_PRESS calling
		// audio.on()) - never eagerly here, since the system itself
		// starts powered off.

		await this.consoleView.renderPad(0);
		await this.consoleView.renderPad(1);

		this.consoleView.setStripContainer(document.getElementById('strip'));

		this.debugPanel = document.getElementById('debug');
		this.debugInfo = document.getElementById('debugInfo');
		this.debugLog = document.getElementById('debugLog');

		const menuToggle = document.getElementById('menuToggle');
		const panelSwapHome = document.getElementById('panelSwapHome');
		const panelSwapHomePrev = document.getElementById('panelSwapHomePrev');
		const panelSwapGuest = document.getElementById('panelSwapGuest');
		const panelSwapGuestNext = document.getElementById('panelSwapGuestNext');
		const debugToggle = document.getElementById('debugToggle');
		const recordToggle = document.getElementById('recordToggle');
		const nav = document.getElementById('nav');

		menuToggle.addEventListener('click', () => {
			nav.classList.toggle('open');
		});

		panelSwapHomePrev.addEventListener('click', () => {
			this.consoleView.prevPanel(0);
		});

		panelSwapHome.addEventListener('click', () => {
			this.consoleView.nextPanel(0);
		});

		panelSwapGuest.addEventListener('click', () => {
			this.consoleView.prevPanel(1);
		});

		panelSwapGuestNext.addEventListener('click', () => {
			this.consoleView.nextPanel(1);
		});

		debugToggle.addEventListener('click', () => {
			this.debugPanel.classList.toggle('open');
		});

		recordToggle.addEventListener('click', () => {
			const system = this.consoleView.console.system;
			if (!system.recorder) {
				system.recorder = new Recorder(system);
				recordToggle.classList.add('recording');
			} else {
				const recording = system.recorder.recording;
				system.recorder = null;
				recordToggle.classList.remove('recording');
				fetch('/record', {
					method: 'POST',
					headers: { 'Content-Type': 'application/json' },
					body: JSON.stringify({ game: system.game.name.toLowerCase(), seed: system.seed, resolution: system.strip.length, recording }),
				});
			}
		});
	}

	startLoop() {
		const frame = () => {
			this.loop();
			this.animationFrame = requestAnimationFrame(frame);
		};
		this.animationFrame = requestAnimationFrame(frame);
	}

	stopLoop() {
		cancelAnimationFrame(this.animationFrame);
	}

	async startAudioLoop() {
		const audio = this.consoleView.console.system.audio;
		if (!audio.context) {
			audio.context = new AudioContext();
			Sample.system = this.consoleView.console.system;
			await audio.context.audioWorklet.addModule('/v0/platform/browser/worklet/Application.js?v=' + Date.now());
			audio.node = new AudioWorkletNode(audio.context, 'audio-processor', {
				numberOfInputs: 0,
				numberOfOutputs: 1,
				outputChannelCount: [2],
			});
			audio.node.port.onmessage = audio.handleMessage.bind(audio);
			audio.node.connect(audio.context.destination);
			audio.loadSamples();
		}
		await audio.context.resume();
	}

	async stopAudioLoop() {
		const audio = this.consoleView.console.system.audio;
		if (audio.context) {
			await audio.context.suspend();
		}
	}

	async loadGame(gameId) {
		if (!this.consoleView) {
			await this.setup(120);
		}
		this.consoleView.console.system.loadGame(gameId);
		document.getElementById('nav').classList.remove('open');
	}

	updateDebug() {
		if (!this.debugPanel.classList.contains('open')) {
			return;
		}
		const game = this.consoleView.console.system.game;
		let info =
			`clock.time: ${this.consoleView.console.system.clock.time.toFixed(3)}\n` +
			`system.uptime: ${this.consoleView.console.system.uptime.toFixed(3)}\n` +
			`system.state: ${this.consoleView.console.system.state}\n` +
			`game.state: ${game ? game.state : '-'}\n` +
			`game.time: ${game ? game.time.toFixed(3) : '-'}\n` +
			`game.level: ${game ? game.level : '-'}`;

		if (game?.tracker) {
			info +=
				`\ntracker.position: ${game.tracker.position.toFixed(3)}\n` +
				`tracker.segment: ${game.tracker.segment}\n` +
				`tracker.bar: ${game.tracker.bar}\n` +
				`tracker.beat: ${game.tracker.beat}`;
		}
		if (this.consoleView.view instanceof StripView3D && this.consoleView.composeMode) {
			const view = this.consoleView.view;
			info +=
				`\nstrip.position: ${view.stripGroup.position.x.toFixed(2)}, ${view.stripGroup.position.y.toFixed(2)}, ${view.stripGroup.position.z.toFixed(2)}\n` +
				`strip.rotation: ${view.stripGroup.rotation.x.toFixed(3)}, ${view.stripGroup.rotation.y.toFixed(3)}, ${view.stripGroup.rotation.z.toFixed(3)}\n` +
				`camera.theta: ${view.cameraTheta.toFixed(3)}\n` +
				`camera.phi: ${view.cameraPhi.toFixed(3)}\n` +
				`camera.radius: ${view.cameraRadius.toFixed(2)}`;
		}

		this.debugInfo.textContent = info;

		const lines = this.consoleView.console.system.logLines;
		if (lines.length !== this.lastLoggedLineCount) {
			this.lastLoggedLineCount = lines.length;
			this.debugLog.textContent = lines.join('\n');
			this.debugLog.scrollTop = this.debugLog.scrollHeight;
		}
	}

	loop() {
		this.consoleView.console.loop();
		this.consoleView.updateView();
		this.updateDebug();

		const audio = this.consoleView.console.system.audio;
		const isRunning = audio.context && audio.context.state === 'running';
		if (this.consoleView.console.system.state === SystemState.OFF) {
			if (isRunning) this.stopAudioLoop();
		} else if (!isRunning) {
			this.startAudioLoop();
		}
	}
}
