import { Command } from './Command.js';
import { Library } from '../../var/v0/Library.js';

// Same plasma-gradient technique as MoodLight's _plasmaRender/_themeColor,
// kept to a single dark-blue palette instead of MoodLight's switchable themes.
const BG_SPEED = 0.5;
const BG_SCALE = 1.5;
const BG_WARP = 0.35;
const BG_STOPS = [[0, 0, 18], [8, 24, 70], [20, 55, 120]];

// Entries sit end-to-end on a virtual track, ENTRY_WIDTH apart - same width
// as an icon's 60px capture resolution, so icon pixels can later be sampled
// onto it 1:1. Selecting prev/next just scrolls the track to the new
// entry's position, eased out, so the old entry slides off one side as the
// new one slides in from the other - same "one strip, shifted view" trick
// Cars.js/World2D already use for first-person projection, just linear
// here instead of perspective.
const ENTRY_WIDTH = 60;
const SLIDE_DURATION = 0.35;

function easeOutCubic(t) {
	return 1 - (1 - t) ** 3;
}

function lerp(a, b, t) {
	return a + (b - a) * t;
}

function sampleGradient(stops, t) {
	const clamped = Math.max(0, Math.min(1, t));
	const segments = stops.length - 1;
	const scaled = clamped * segments;
	const idx = Math.min(segments - 1, Math.floor(scaled));
	const frac = scaled - idx;
	const a = stops[idx];
	const b = stops[idx + 1];
	return [lerp(a[0], b[0], frac), lerp(a[1], b[1], frac), lerp(a[2], b[2], frac)];
}

function plasmaValue(pos, t, scale) {
	const twoPi = Math.PI * 2;
	const x = pos * scale * twoPi;
	const warp = BG_WARP * Math.sin(t * 0.31 + x * 0.5);
	let v = 0;
	v += Math.sin(x + warp + t);
	v += Math.sin(x * 1.7 - t * 0.8 + 2.1);
	v += Math.sin(x * 0.46 + t * 1.6 + 4.0);
	v += Math.sin((x + warp) * 2.3 - t * 1.1);
	return v * 0.25;
}

export class Menu {
	constructor(system) {
		this.system = system;
		this.phase = 0.0;
		this.colors = {
			[Library.AppID.MOOD_LIGHT]: 0xA53FA5,
			[Library.AppID.CUBES]: 0x82C2BC,
			[Library.AppID.TIMER]: 0x6BD1D1,
			[Library.AppID.SIGN]: 0xB35A00,
			[Library.AppID.SIGNALER]: 0xB35A00,
			[Library.AppID.DEMO_SCENE]: 0x532053,
			[Library.AppID.DARTS]: 0x942E2E,
			[Library.AppID.BRONTOSAURUS]: 0xB48AB3,
			[Library.AppID.FLOPPY_PIXEL]: 0xE5CCD0,
			[Library.AppID.YELLOW_DOT]: 0xEEEE88,
			[Library.AppID.RACE]: 0xC89DC8,
			[Library.AppID.SEQUENCE]: 0x2D602D,
			[Library.AppID.SLOTS]: 0xBBA570,
			[Library.AppID.STACK]: 0x111177,
			[Library.AppID.GOLF]: 0x2E7D32,
			[Library.AppID.MEMORY_MATCH]: 0xC2A14D,
			[Library.AppID.SHOOTERS]: 0x5E8C61,
		};
		this.selected = 0;
		this.slideFrom = 0;
		this.slideT = 1.0;
	}

	loop() {
		const pixels = this.system.strip.pixels;
		const resolution = this.system.strip.length;
		const dt = this.system.clock.delta;

		this.phase += dt * BG_SPEED;
		for (let i = 0; i < resolution; i++) {
			const pos = i / resolution;
			const v = plasmaValue(pos, this.phase, BG_SCALE);
			const [r, g, b] = sampleGradient(BG_STOPS, (v + 1) * 0.5);
			pixels[i] = (Math.round(r) << 16) | (Math.round(g) << 8) | Math.round(b);
		}

		if (this.slideT < 1.0) {
			this.slideT = Math.min(1.0, this.slideT + dt / SLIDE_DURATION);
		}
		const eased = easeOutCubic(this.slideT);
		// Entries are spaced a full resolution apart on the track - each
		// one gets its own screen-width slot, with its 60px block centered
		// inside it - so at rest the viewport covers exactly one slot and
		// no neighbor is anywhere nearby. Sliding moves the viewport by a
		// full resolution, like swapping the whole screen; the old and new
		// blocks only ever share the screen for the instant their edges
		// cross during that slide.
		const scrollOffset = lerp(this.slideFrom * resolution, this.selected * resolution, eased);
		const centerOffset = Math.floor((resolution - ENTRY_WIDTH) / 2);

		for (let i = 0; i < resolution; i++) {
			const trackPos = i + scrollOffset;
			const entryIndex = Math.floor(trackPos / resolution);
			const localPos = trackPos - entryIndex * resolution;
			if (localPos < centerOffset || localPos >= centerOffset + ENTRY_WIDTH) {
				continue;
			}
			pixels[i] = this.colors[this.system.settings.apps[entryIndex]];
		}
	}

	handleInput(pad, command) {
		if (command === Command.PREV_SHORT_PRESS) {
			if (this.selected > 0) {
				this.slideFrom = this.selected;
				this.selected -= 1;
				this.slideT = 0.0;
				this.system.audio.playCustom(1000, 'SINUS', 0.05, 0.0, 0.03, 0.0, 0.02);
			}
		} else if (command === Command.NEXT_SHORT_PRESS) {
			const apps = this.system.settings.apps;
			let count = 0;
			while (count < apps.length && apps[count] !== null) {
				count++;
			}
			if (this.selected < count - 1) {
				this.slideFrom = this.selected;
				this.selected += 1;
				this.slideT = 0.0;
				this.system.audio.playCustom(1000, 'SINUS', 0.05, 0.0, 0.03, 0.0, 0.02);
			}
		}
	}
}
