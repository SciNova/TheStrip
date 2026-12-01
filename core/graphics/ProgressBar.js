import { Widget } from './Widget.js';
import { Color } from '../Color.js';

export class ProgressBar extends Widget {
	constructor(game, location, size, barRatio = 1.0, inverted = false, color = 0x000000, onColor = Color.YELLOW, offColor = Color.DARK_YELLOW, fadeIn = 0.5, fadeOut = 0.5, onSegments = null) {
		super(game, location, size, inverted, fadeIn, fadeOut);
		this.barRatio = barRatio;
		this.color = color;
		this.onColor = onColor;
		this.offColor = offColor;
		this.onSegments = onSegments;
		this.value = 0.0;
	}

	renderPixel(i) {
		const barSize = this.size * this.barRatio;
		const barStart = (this.size - barSize) / 2;
		if (i < barStart || i >= barStart + barSize) {
			return this.color;
		}
		if (this.onSegments) {
			const segmentIndex = Math.floor((i - barStart) / barSize * this.onSegments.length);
			const filledSegments = Math.round(this.value * this.onSegments.length);
			return segmentIndex < filledSegments ? this.onSegments[segmentIndex] : this.offColor;
		}
		const filled = Math.min(Math.round(this.value * barSize), barSize);
		return i - barStart < filled ? this.onColor : this.offColor;
	}
}
