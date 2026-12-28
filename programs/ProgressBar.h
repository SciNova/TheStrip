#ifndef PROGRESS_BAR_H
#define PROGRESS_BAR_H

#include "Sprite.h"
#include "Color.h"

// A bar that fills up with value (0 to 1). The bar takes barRatio of the
// sprite, in the middle, and the rest is color. With segments, it fills one
// colored segment at a time instead of onColor.
class ProgressBar : public Sprite {
public:
	ProgressBar(Program &program, uint32_t size) {
		this->program = &program;
		this->size = size;
		pixels = new uint32_t[this->size];
		clear();
	}

	float value = 0.0f;
	float barRatio = 1.0f;
	uint32_t color = Color::BLACK;
	uint32_t onColor = Color::YELLOW;
	uint32_t offColor = 0x999900;
	const uint32_t *segments = nullptr;
	uint32_t segmentCount = 0;

	void update() {
		float barSize = size * barRatio;
		float barStart = (size - barSize) / 2;
		for (uint32_t i = 0; i < size; i++)
			pixels[i] = pixel(i, barSize, barStart);
		Sprite::update();
	}

private:
	uint32_t pixel(uint32_t i, float barSize, float barStart) {
		if (i < barStart || i >= barStart + barSize)
			return color;
		if (segments) {
			uint32_t segment = (uint32_t)program->floor((i - barStart) / barSize * segmentCount);
			uint32_t filled = (uint32_t)program->round(value * segmentCount);
			return segment < filled ? segments[segment] : offColor;
		}
		float filled = program->min(program->round(value * barSize), barSize);
		return i - barStart < filled ? onColor : offColor;
	}
};

#endif
