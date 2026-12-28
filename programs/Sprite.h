#ifndef SPRITE_H
#define SPRITE_H

#include <stdint.h>

#include "Align.h"
#include "Edge.h"
#include "Program.h"

enum class Fade {
	OFF,
	IN,
	ON,
	OUT,
};

// A row of pixels drawn onto the program's strip at a position, with its
// alignment, edge handling, scale and fade. It owns its pixels.
class Sprite {
public:
	static constexpr uint32_t TRANSPARENT = 0xFF000000;

	Sprite(Program &program, uint32_t size) {
		this->program = &program;
		this->size = size;
		pixels = new uint32_t[this->size];
		clear();
	}

	~Sprite() {
		delete[] pixels;
	}

	Sprite(const Sprite &) = delete;
	Sprite &operator=(const Sprite &) = delete;

	// where and how it lands on the strip
	float position = 0;
	Align align = Align::CENTER;
	Edge edge = Edge::CLIP;
	float scale = 1.0f;
	bool inverted = false;

	// fading, on the program's clock, so it stops when the program is paused
	Fade state = Fade::ON;
	float alpha = 1.0f;
	bool blend = false;

	// fade in seconds; 0 shows it at once
	void show(float fade = 0.5f) {
		if (fade <= 0) {
			state = Fade::ON;
			alpha = 1.0f;
			return;
		}
		state = Fade::IN;
		timestamp = program->time;
		duration = (uint32_t)(fade * 1000000);
	}

	// fade in seconds; 0 hides it at once
	void hide(float fade = 0.5f) {
		if (fade <= 0) {
			state = Fade::OFF;
			alpha = 0.0f;
			return;
		}
		state = Fade::OUT;
		timestamp = program->time;
		duration = (uint32_t)(fade * 1000000);
	}

	void update() {
		if (state != Fade::IN && state != Fade::OUT)
			return;
		uint32_t elapsed = program->time - timestamp;
		float t = elapsed >= duration ? 1.0f : (float)elapsed / duration;
		if (state == Fade::IN) {
			alpha = t;
			if (t >= 1.0f)
				state = Fade::ON;
		} else {
			alpha = 1.0f - t;
			if (t >= 1.0f)
				state = Fade::OFF;
		}
	}

	void render() {
		if (state == Fade::OFF || scale <= 0)
			return;

		int resolution = (int)program->resolution;
		int scaled = (int)program->ceil(size * scale);
		if (scaled % 2 == 0)
			scaled++;

		int at = (int)program->round(position);
		int start;
		if (align == Align::CENTER)
			start = at - (scaled - 1) / 2;
		else if (align == Align::FORWARD)
			start = at;
		else
			start = at - scaled + 1;

		for (int i = 0; i < scaled; i++) {
			float offset = i - (scaled - 1) / 2.0f;
			int source = (int)program->round((size - 1) / 2.0f + offset / scale);
			if (source < 0 || source >= (int)size)
				continue;
			if (inverted)
				source = size - 1 - source;
			uint32_t color = pixels[source];
			if (color == TRANSPARENT)
				continue;

			int p = start + i;
			if (edge == Edge::CLIP) {
				if (p < 0 || p >= resolution)
					continue;
			} else if (edge == Edge::MIRROR) {
				if (resolution <= 1) {
					p = 0;
				} else {
					while (p < 0 || p >= resolution)
						p = p < 0 ? -p : 2 * (resolution - 1) - p;
				}
			} else {
				p = ((p % resolution) + resolution) % resolution;
			}

			program->pixels[p] = draw(program->pixels[p], color);
		}
	}

protected:
	Program *program = nullptr;
	uint32_t size = 0;
	uint32_t *pixels = nullptr;
	uint32_t timestamp = 0;
	uint32_t duration = 0;

	// for subclasses, which set program, size and pixels in their own constructor
	Sprite() {
	}

	void clear() {
		for (uint32_t i = 0; i < size; i++)
			pixels[i] = TRANSPARENT;
	}

	// a color scaled by a brightness from 0 to 1
	static uint32_t dim(uint32_t color, float brightness) {
		uint32_t r = (uint32_t)(((color >> 16) & 0xFF) * brightness);
		uint32_t g = (uint32_t)(((color >> 8) & 0xFF) * brightness);
		uint32_t b = (uint32_t)((color & 0xFF) * brightness);
		return (r << 16) | (g << 8) | b;
	}

private:
	// the pixel as it lands, with the fade: faded to black, or mixed with what is under it
	uint32_t draw(uint32_t under, uint32_t color) {
		if (alpha >= 1.0f)
			return color;
		if (!blend)
			return dim(color, alpha);
		return dim(under, 1.0f - alpha) + dim(color, alpha);
	}
};

#endif
