#include "ProgressBar.h"
#include <math.h>

ProgressBar::ProgressBar(Game* game, int location, int size, uint32_t color, bool inverted) : Widget(game, location, size, inverted) {
	this->color = color;
	value = 0.0;
}

uint32_t ProgressBar::renderPixel(int i) {
	int filled = fmin(round(value * size), size);
	return i < filled ? color : 0x000000;
}
