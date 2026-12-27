const PadButton = {
	A: 0, B: 1, C: 2, D: 3,
	X: 4, Y: 5, Z: 6, W: 7,
	FIRE: 8, FIRE2: 9,
	UP: 10, DOWN: 11, LEFT: 12, RIGHT: 13,
	POWER: 14, MENU: 15, PLAY_PAUSE: 16,
	BT: 17, BT_BLE: 17,
	NEXT: 18, PREV: 19,
};

Module.onRuntimeInitialized = () => {
	const stripDom = document.getElementById('strip');
	const pixelElements = [];
	let pixelsPtr = 0;

	const keyStates = {};

	document.addEventListener('keydown', (event) => {
		keyStates[event.key.toLowerCase()] = true;
		keyStates['shift'] = event.shiftKey;
		keyStates['ctrl'] = event.ctrlKey;
		sendPins();
	});
	document.addEventListener('keyup', (event) => {
		keyStates[event.key.toLowerCase()] = false;
		keyStates['shift'] = event.shiftKey;
		keyStates['ctrl'] = event.ctrlKey;
		sendPins();
	});

	function sendPins() {
		let hostPins = 0;
		let guestPins = 0;

		if (keyStates['1']) hostPins |= 1 << PadButton.A;
		if (keyStates['2']) hostPins |= 1 << PadButton.B;
		if (keyStates['3']) hostPins |= 1 << PadButton.C;
		if (keyStates['4']) hostPins |= 1 << PadButton.D;
		if (keyStates['5']) hostPins |= 1 << PadButton.FIRE;
		if (keyStates['6']) hostPins |= 1 << PadButton.FIRE2;

		if (keyStates['q']) guestPins |= 1 << PadButton.A;
		if (keyStates['w']) guestPins |= 1 << PadButton.B;
		if (keyStates['e']) guestPins |= 1 << PadButton.C;
		if (keyStates['r']) guestPins |= 1 << PadButton.D;
		if (keyStates['t']) guestPins |= 1 << PadButton.FIRE;
		if (keyStates['y']) guestPins |= 1 << PadButton.FIRE2;

		if (keyStates['arrowup']) {
			if (keyStates['shift']) guestPins |= 1 << PadButton.UP;
			else hostPins |= 1 << PadButton.UP;
		}
		if (keyStates['arrowdown']) {
			if (keyStates['shift']) guestPins |= 1 << PadButton.DOWN;
			else hostPins |= 1 << PadButton.DOWN;
		}
		if (keyStates['arrowleft']) {
			if (keyStates['ctrl']) {
				if (keyStates['shift']) guestPins |= 1 << PadButton.PREV;
				else hostPins |= 1 << PadButton.PREV;
			} else if (keyStates['shift']) {
				guestPins |= 1 << PadButton.LEFT;
			} else {
				hostPins |= 1 << PadButton.LEFT;
			}
		}
		if (keyStates['arrowright']) {
			if (keyStates['ctrl']) {
				if (keyStates['shift']) guestPins |= 1 << PadButton.NEXT;
				else hostPins |= 1 << PadButton.NEXT;
			} else if (keyStates['shift']) {
				guestPins |= 1 << PadButton.RIGHT;
			} else {
				hostPins |= 1 << PadButton.RIGHT;
			}
		}

		if (keyStates['p']) {
			if (keyStates['shift']) guestPins |= 1 << PadButton.POWER;
			else hostPins |= 1 << PadButton.POWER;
		}
		if (keyStates['m']) {
			if (keyStates['shift']) guestPins |= 1 << PadButton.MENU;
			else hostPins |= 1 << PadButton.MENU;
		}
		if (keyStates['enter']) {
			if (keyStates['shift']) guestPins |= 1 << PadButton.PLAY_PAUSE;
			else hostPins |= 1 << PadButton.PLAY_PAUSE;
		}

		Module.ccall('set_host_pins', null, ['number'], [hostPins]);
		Module.ccall('set_guest_pins', null, ['number'], [guestPins]);
	}

	function update() {
		if (pixelElements.length === 0) {
			const resolution = Module.ccall('get_resolution', 'number', [], []);
			if (resolution === 0) {
				requestAnimationFrame(update);
				return;
			}
			pixelsPtr = Module.ccall('get_pixels', 'number', [], []);
			for (let i = 0; i < resolution; i++) {
				const div = document.createElement('div');
				div.className = 'pixel';
				stripDom.appendChild(div);
				pixelElements.push(div);
			}
		}
		for (let i = 0; i < pixelElements.length; i++) {
			const base = pixelsPtr + i * 4;
			const b = Module.HEAPU8[base];
			const g = Module.HEAPU8[base + 1];
			const r = Module.HEAPU8[base + 2];
			pixelElements[i].style.backgroundColor = `rgb(${r}, ${g}, ${b})`;
		}
		requestAnimationFrame(update);
	}
	requestAnimationFrame(update);
};
