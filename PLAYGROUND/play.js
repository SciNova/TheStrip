// The playground's page for one program: the strip, the two pads with their
// system rows, the bottom bar and the keyboard. It only keeps track of which
// buttons are pressed on each pad (a bitmask of pins, numbered like the
// kernal's), and hands them to setPins, which the wasm build will provide.

import { Blab } from './Blab.js';
import { StripView3D } from './StripView3D.js';

const PadButton = {
	A: 0, B: 1, C: 2, D: 3,
	X: 4, Y: 5, Z: 6, W: 7,
	FIRE: 8, FIRE2: 9,
	UP: 10, DOWN: 11, LEFT: 12, RIGHT: 13,
	POWER: 14, MENU: 15, PLAY_PAUSE: 16,
	BT: 17, NEXT: 18, PREV: 19,
};

// each panel's buttons, in the order of the data-code elements in its svg
const PANELS = [
	['MPP-X', ['LEFT', 'RIGHT', 'UP', 'DOWN', 'A', 'B', 'C', 'D', 'FIRE', 'FIRE2']],
	['NONE', []],
];

// the system row's buttons, by their data-sys number; BT (1) is on the pad but does nothing here
const SYSTEM = ['POWER', 'BT', 'MENU', 'PREV', 'NEXT', 'PLAY_PAUSE'];

const HOME = 0;
const GUEST = 1;

const pins = [0, 0];
const panels = [PANELS.length - 1, PANELS.length - 1];      // both pads start with none
const svgs = {};
let pixels = [];
let colors = [];            // the strip's pixels as 0xRRGGBB, drawn by the flat view or the 3D view
let view3D = null;
let is3D = false;
let compose = false;
let lastDraw3D = 0;
let wasm = false;

window.setPins = window.setPins || (() => {});

function setButton(pad, name, down) {
	const bit = 1 << PadButton[name];
	pins[pad] = down ? pins[pad] | bit : pins[pad] & ~bit;
	window.setPins(pins[HOME], pins[GUEST]);
	updateDebug();
}

function press(el, pad, name) {
	el.addEventListener('mousedown', () => setButton(pad, name, true));
	el.addEventListener('mouseup', () => setButton(pad, name, false));
	el.addEventListener('touchstart', (e) => { e.preventDefault(); setButton(pad, name, true); });
	el.addEventListener('touchend', (e) => { e.preventDefault(); setButton(pad, name, false); });
}

async function renderPad(pad) {
	const column = document.querySelectorAll('.padColumn')[pad];
	const panelDiv = column.querySelector('div:not(.systemRow)');
	const systemRow = column.querySelector('.systemRow');
	const [model, buttons] = PANELS[panels[pad]];

	if (model === 'NONE') {
		panelDiv.innerHTML = '';
	} else {
		if (!svgs[model]) {
			svgs[model] = await (await fetch(`/svg/panels/${model}.svg`)).text();
		}
		panelDiv.innerHTML = svgs[model];
		panelDiv.querySelectorAll('[data-code]').forEach((el, i) => press(el, pad, buttons[i]));
	}
	panelDiv.style.display = model === 'NONE' ? 'none' : 'block';

	// the base's front wall with its system buttons, above the panel
	if (!svgs['MP-B']) {
		svgs['MP-B'] = await (await fetch('/svg/panels/MP-B.svg')).text();
	}
	systemRow.innerHTML = model === 'NONE' ? '' : svgs['MP-B'];
	systemRow.querySelectorAll('[data-sys]').forEach((el) => press(el, pad, SYSTEM[Number(el.dataset.sys)]));
	systemRow.style.display = model === 'NONE' ? 'none' : 'flex';
}

function switchPanel(pad, step) {
	pins[pad] = 0;
	panels[pad] = (panels[pad] + step + PANELS.length) % PANELS.length;
	renderPad(pad);
	window.setPins(pins[HOME], pins[GUEST]);
	updateDebug();
}

function setResolution(resolution) {
	colors = new Array(resolution).fill(0);
	buildView();
}

// the flat view is a div per pixel, the 3D view a three.js scene; both draw colors
function buildView() {
	const strip = document.getElementById('strip');
	if (view3D) {
		view3D.cleanup();
		view3D = null;
	}
	strip.innerHTML = '';
	pixels = [];
	if (is3D) {
		view3D = new StripView3D(strip, colors.length, () => compose);
		return;
	}
	for (let i = 0; i < colors.length; i++) {
		const div = document.createElement('div');
		div.className = 'pixel';
		div.style.backgroundColor = '#000';
		strip.appendChild(div);
		pixels.push(div);
	}
}

function toggle3D() {
	is3D = !is3D;
	buildView();
}

// the 3D view repaints at most 15 times a second, as in v0: a WebGL scene is expensive
function frame(now) {
	if (wasm) {
		const resolution = Module.ccall('get_resolution', 'number', [], []);
		if (resolution !== colors.length) {
			setResolution(resolution);
			updateDebug();
		}
		const pointer = Module.ccall('get_pixels', 'number', [], []);
		for (let i = 0; i < colors.length; i++) {
			const base = pointer + i * 4;
			colors[i] = (Module.HEAPU8[base + 2] << 16) | (Module.HEAPU8[base + 1] << 8) | Module.HEAPU8[base];
		}
	}
	if (view3D) {
		if (now - lastDraw3D >= 1000 / 15) {
			lastDraw3D = now;
			view3D.update(colors);
		}
	} else {
		for (let i = 0; i < pixels.length; i++) {
			pixels[i].style.backgroundColor = '#' + colors[i].toString(16).padStart(6, '0');
		}
	}
	requestAnimationFrame(frame);
}

function pressed(pad) {
	return Object.keys(PadButton).filter((name) => pins[pad] & (1 << PadButton[name])).join(' ') || '-';
}

function updateDebug() {
	log.write(
		`resolution: ${colors.length}\n` +
		`home: ${PANELS[panels[HOME]][0]}, pins ${pins[HOME]}: ${pressed(HOME)}\n` +
		`guest: ${PANELS[panels[GUEST]][0]}, pins ${pins[GUEST]}: ${pressed(GUEST)}`);
}

// the same keys as v0's playground
const KEYS = {
	'1': [HOME, 'A'], '2': [HOME, 'B'], '3': [HOME, 'C'], '4': [HOME, 'D'],
	'5': [HOME, 'FIRE'], '6': [HOME, 'FIRE2'],
	'ArrowUp': [HOME, 'UP'], 'ArrowDown': [HOME, 'DOWN'], 'ArrowLeft': [HOME, 'LEFT'], 'ArrowRight': [HOME, 'RIGHT'],
	'7': [GUEST, 'FIRE'],
};
// system buttons go to the home pad
const SYSTEM_KEYS = { 'p': 'POWER', 'm': 'MENU', '[': 'PREV', ']': 'NEXT', ' ': 'PLAY_PAUSE' };

function handleKey(e, down) {
	if (e.target.closest && e.target.closest('input, textarea')) {
		return;
	}
	// in the 3D view's compose mode, the arrows move the strip instead of pressing the pad
	if (view3D && compose && e.key.startsWith('Arrow')) {
		return;
	}
	if (down && e.key.toLowerCase() === 'v') {
		toggle3D();
	}
	if (down && e.key.toLowerCase() === 'c') {
		compose = !compose;
	}
	if (KEYS[e.key]) {
		setButton(...KEYS[e.key], down);
		if (e.key.startsWith('Arrow')) e.preventDefault();
	}
	const system = SYSTEM_KEYS[e.key.toLowerCase()];
	if (system) {
		setButton(HOME, system, down);
		if (e.key === ' ') e.preventDefault();
	}
	if (down && !e.ctrlKey && (e.key === '+' || e.key === '-')) {
		switchPanel(HOME, e.key === '+' ? 1 : -1);
	}
	if (down && e.key === 'F1') {
		e.preventDefault();
		help.toggle();
	}
	if (down && e.key === 'F11') {
		e.preventDefault();
		if (!document.fullscreenElement) document.documentElement.requestFullscreen();
		else document.exitFullscreen();
	}
}

document.addEventListener('keydown', (e) => handleKey(e, true));
document.addEventListener('keyup', (e) => handleKey(e, false));

document.getElementById('panelSwapHomePrev').addEventListener('click', () => switchPanel(HOME, -1));
document.getElementById('panelSwapHome').addEventListener('click', () => switchPanel(HOME, 1));
document.getElementById('panelSwapGuest').addEventListener('click', () => switchPanel(GUEST, -1));
document.getElementById('panelSwapGuestNext').addEventListener('click', () => switchPanel(GUEST, 1));
// a resolution button reloads the page at that resolution, so the program starts over with it
document.querySelectorAll('[data-resolution]').forEach((el) => {
	el.addEventListener('click', () => { location.search = '?resolution=' + el.dataset.resolution; });
});
document.getElementById('view3DToggle').addEventListener('click', () => toggle3D());
document.getElementById('composeToggle').addEventListener('click', () => { compose = !compose; });
document.getElementById('debugToggle').addEventListener('click', () => log.toggle());
document.getElementById('helpToggle').addEventListener('click', () => help.toggle());

// the program's wasm build, when there is one: the pins go in, the strip's pixels come out
function startWasm() {
	window.setPins = (home, guest) => {
		Module.ccall('set_host_pins', null, ['number'], [home]);
		Module.ccall('set_guest_pins', null, ['number'], [guest]);
	};
	window.setPins(pins[HOME], pins[GUEST]);
	wasm = true;
}

const log = new Blab();
log.element.addEventListener('click', () => log.close());
// the help covers the page's content, and its text is the help template
const help = new Blab();
document.querySelector('main').append(help.element);
help.element.addEventListener('click', () => help.close());
help.element.append(document.getElementById('help').content.cloneNode(true));

setResolution(window.resolution);
renderPad(HOME);
renderPad(GUEST);
updateDebug();

requestAnimationFrame(frame);

if (window.wasmReady) {
	startWasm();
} else if (typeof Module !== 'undefined') {
	window.onWasmReady = startWasm;
}
