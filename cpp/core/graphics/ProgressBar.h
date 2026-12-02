#pragma once

#include "Widget.h"

class ProgressBar : public Widget {
public:
	uint32_t color;
	float value;

	ProgressBar(Game* game, int location, int size, uint32_t color, bool inverted = false);

	uint32_t renderPixel(int i) override;
};
