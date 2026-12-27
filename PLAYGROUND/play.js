// The playground's page for one program: the strip, the two pads with their
// system rows, the bottom bar and the keyboard. It only keeps track of which
// buttons are pressed on each pad (a bitmask of pins, numbered like the
// kernal's), and hands them to setPins, which the wasm build will provide.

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
	const strip = document.getElementById('strip');
	strip.innerHTML = '';
	pixels = [];
	for (let i = 0; i < resolution; i++) {
		const div = document.createElement('div');
		div.className = 'pixel';
		div.style.backgroundColor = '#000';
		strip.appendChild(div);
		pixels.push(div);
	}
}

function pressed(pad) {
	return Object.keys(PadButton).filter((name) => pins[pad] & (1 << PadButton[name])).join(' ') || '-';
}

function updateDebug() {
	document.getElementById('debugInfo').textContent =
		`resolution: ${pixels.length}\n` +
		`home: ${PANELS[panels[HOME]][0]}, pins ${pins[HOME]}: ${pressed(HOME)}\n` +
		`guest: ${PANELS[panels[GUEST]][0]}, pins ${pins[GUEST]}: ${pressed(GUEST)}`;
}

// the same keys as v0's playground
const KEYS = {
	'1': [HOME, 'A'], '2': [HOME, 'B'], '3': [HOME, 'C'], '4': [HOME, 'D'],
	'5': [HOME, 'FIRE'], 'Enter': [HOME, 'FIRE'], '6': [HOME, 'FIRE2'],
	'ArrowUp': [HOME, 'UP'], 'ArrowDown': [HOME, 'DOWN'], 'ArrowLeft': [HOME, 'LEFT'], 'ArrowRight': [HOME, 'RIGHT'],
	'7': [GUEST, 'A'], '8': [GUEST, 'B'], '9': [GUEST, 'C'], '0': [GUEST, 'D'],
};
// system buttons go to the home pad, or to the guest pad with Shift
const SYSTEM_KEYS = { 'p': 'POWER', 'm': 'MENU', '[': 'PREV', ']': 'NEXT', ' ': 'PLAY_PAUSE' };

function handleKey(e, down) {
	if (e.target.closest && e.target.closest('input, textarea')) {
		return;
	}
	if (KEYS[e.key]) {
		setButton(...KEYS[e.key], down);
		if (e.key.startsWith('Arrow')) e.preventDefault();
	}
	const system = SYSTEM_KEYS[e.key.toLowerCase()];
	if (system) {
		setButton(e.shiftKey ? GUEST : HOME, system, down);
		if (e.key === ' ') e.preventDefault();
	}
	if (down && (e.key === '+' || e.key === '-')) {
		if (e.ctrlKey) e.preventDefault();
		switchPanel(e.ctrlKey ? GUEST : HOME, e.key === '+' ? 1 : -1);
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
document.querySelectorAll('[data-resolution]').forEach((el) => {
	el.addEventListener('click', () => { setResolution(Number(el.dataset.resolution)); updateDebug(); });
});
document.getElementById('debugToggle').addEventListener('click', () => {
	document.getElementById('debug').classList.toggle('open');
});

// the program's wasm build, when there is one: the pins go in, the strip's pixels come out
function startWasm() {
	window.setPins = (home, guest) => {
		Module.ccall('set_host_pins', null, ['number'], [home]);
		Module.ccall('set_guest_pins', null, ['number'], [guest]);
	};
	window.setPins(pins[HOME], pins[GUEST]);

	const draw = () => {
		const resolution = Module.ccall('get_resolution', 'number', [], []);
		if (resolution !== pixels.length) {
			setResolution(resolution);
			updateDebug();
		}
		const pointer = Module.ccall('get_pixels', 'number', [], []);
		for (let i = 0; i < pixels.length; i++) {
			const base = pointer + i * 4;
			const b = Module.HEAPU8[base];
			const g = Module.HEAPU8[base + 1];
			const r = Module.HEAPU8[base + 2];
			pixels[i].style.backgroundColor = `rgb(${r}, ${g}, ${b})`;
		}
		requestAnimationFrame(draw);
	};
	requestAnimationFrame(draw);
}

setResolution(120);
renderPad(HOME);
renderPad(GUEST);
updateDebug();

if (window.wasmReady) {
	startWasm();
} else if (typeof Module !== 'undefined') {
	window.onWasmReady = startWasm;
}
