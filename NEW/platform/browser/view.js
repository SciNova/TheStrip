import { Button, ButtonEvent } from '../../src/hardware/button.js';
import { Command } from '../../src/core/command.js';
import { SystemState } from '../../src/core/kernal.js';

export class View {
	constructor(kernal, application, debugDom, stripDom) {
		this.kernal = kernal;
		this.application = application;
		this.debugDom = debugDom;
		this.stripDom = stripDom;
		this.pixelElements = [];
		for (let i = 0; i < this.kernal.resolution; i++) {
			const div = document.createElement('div');
			div.className = 'pixel';
			this.stripDom.appendChild(div);
			this.pixelElements.push(div);
		}

		this.power = new Button();
		this.menu = new Button();
		this.pause = new Button();
		this.pressed = {};

		document.addEventListener('keydown', (event) => this.pressed[event.key.toLowerCase()] = true);
		document.addEventListener('keyup', (event) => this.pressed[event.key.toLowerCase()] = false);
	}

	loop() {
		let result = this.power.process(!!this.pressed['p']);
		if (result === ButtonEvent.RELEASE) this.kernal.command(Command.POWER_RELEASE);
		else if (result === ButtonEvent.HOLD) this.kernal.command(Command.POWER_HOLD);

		result = this.menu.process(!!this.pressed['m']);
		if (result === ButtonEvent.RELEASE) this.kernal.command(Command.MENU_RELEASE);
		else if (result === ButtonEvent.HOLD) this.kernal.command(Command.MENU_HOLD);

		result = this.pause.process(!!this.pressed['enter']);
		if (result === ButtonEvent.PRESS) this.kernal.command(Command.PAUSE_PRESS);
	}

	render() {
		const uptime = this.kernal.uptime.seconds + this.kernal.uptime.microseconds / 1000000;
		this.debugDom.textContent =
			`kernal.uptime: ${uptime.toFixed(3)}\n` +
			`kernal.state: ${this.kernal.state}\n` +
			`kernal.paused: ${this.kernal.paused}\n` +
			`application.time: ${(this.application.time / 1000000).toFixed(3)}\n` +
			`application.delayTime: ${(this.application.delayTime / 1000000).toFixed(3)}`;

		if (this.kernal.state === SystemState.OFF) {
			for (let i = 0; i < this.kernal.resolution; i++) {
				this.pixelElements[i].style.backgroundColor = 'rgb(0, 0, 0)';
			}
		} else {
			for (let i = 0; i < this.kernal.resolution; i++) {
				const pixel = this.kernal.pixels[i];
				this.pixelElements[i].style.backgroundColor = `rgb(${pixel.r}, ${pixel.g}, ${pixel.b})`;
			}
		}
	}
}
