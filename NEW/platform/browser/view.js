import { SystemState } from '../../kernal/js/kernal.js';
import { PadButton, hostPad, guestPad } from '../../kernal/js/input.js';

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

		this.keyStates = {};

		document.addEventListener('keydown', (event) => {
			this.keyStates[event.key.toLowerCase()] = true;
			this.keyStates['shift'] = event.shiftKey;
			this.keyStates['ctrl'] = event.ctrlKey;
		});
		document.addEventListener('keyup', (event) => {
			this.keyStates[event.key.toLowerCase()] = false;
			this.keyStates['shift'] = event.shiftKey;
			this.keyStates['ctrl'] = event.ctrlKey;
		});
	}

	loop() {
		let hostPins = 0;
		let guestPins = 0;

		if (this.keyStates['1']) hostPins |= 1 << PadButton.A;
		if (this.keyStates['2']) hostPins |= 1 << PadButton.B;
		if (this.keyStates['3']) hostPins |= 1 << PadButton.C;
		if (this.keyStates['4']) hostPins |= 1 << PadButton.D;
		if (this.keyStates['5']) hostPins |= 1 << PadButton.FIRE;
		if (this.keyStates['6']) hostPins |= 1 << PadButton.FIRE2;

		if (this.keyStates['q']) guestPins |= 1 << PadButton.A;
		if (this.keyStates['w']) guestPins |= 1 << PadButton.B;
		if (this.keyStates['e']) guestPins |= 1 << PadButton.C;
		if (this.keyStates['r']) guestPins |= 1 << PadButton.D;
		if (this.keyStates['t']) guestPins |= 1 << PadButton.FIRE;
		if (this.keyStates['y']) guestPins |= 1 << PadButton.FIRE2;

		if (this.keyStates['arrowup']) {
			if (this.keyStates['shift']) guestPins |= 1 << PadButton.UP;
			else hostPins |= 1 << PadButton.UP;
		}
		if (this.keyStates['arrowdown']) {
			if (this.keyStates['shift']) guestPins |= 1 << PadButton.DOWN;
			else hostPins |= 1 << PadButton.DOWN;
		}
		if (this.keyStates['arrowleft']) {
			if (this.keyStates['ctrl']) {
				if (this.keyStates['shift']) guestPins |= 1 << PadButton.PREV;
				else hostPins |= 1 << PadButton.PREV;
			} else if (this.keyStates['shift']) {
				guestPins |= 1 << PadButton.LEFT;
			} else {
				hostPins |= 1 << PadButton.LEFT;
			}
		}
		if (this.keyStates['arrowright']) {
			if (this.keyStates['ctrl']) {
				if (this.keyStates['shift']) guestPins |= 1 << PadButton.NEXT;
				else hostPins |= 1 << PadButton.NEXT;
			} else if (this.keyStates['shift']) {
				guestPins |= 1 << PadButton.RIGHT;
			} else {
				hostPins |= 1 << PadButton.RIGHT;
			}
		}

		if (this.keyStates['p']) {
			if (this.keyStates['shift']) guestPins |= 1 << PadButton.POWER;
			else hostPins |= 1 << PadButton.POWER;
		}
		if (this.keyStates['m']) {
			if (this.keyStates['shift']) guestPins |= 1 << PadButton.MENU;
			else hostPins |= 1 << PadButton.MENU;
		}
		if (this.keyStates['enter']) {
			if (this.keyStates['shift']) guestPins |= 1 << PadButton.PLAY_PAUSE;
			else hostPins |= 1 << PadButton.PLAY_PAUSE;
		}

		hostPad.pinsIn = hostPins;
		hostPad.loop();
		guestPad.pinsIn = guestPins;
		guestPad.loop();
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
				const r = (pixel >> 16) & 0xFF;
				const g = (pixel >> 8) & 0xFF;
				const b = pixel & 0xFF;
				this.pixelElements[i].style.backgroundColor = `rgb(${r}, ${g}, ${b})`;
			}
		}
	}
}
