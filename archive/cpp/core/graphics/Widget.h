#pragma once

#include <stdint.h>
#include "WidgetState.h"

class Game;

class Widget {
public:
	Game* game;
	int location;
	int size;
	bool inverted;
	float fade;
	WidgetState state;
	float timestamp;
	float startTime;
	float alpha;
	bool blend;

	Widget(Game* game, int location, int size, bool inverted = false, float fade = 0.5);

	void start();
	void show();
	void hide();
	void fadeIn();
	void fadeOut();
	void update();
	void render();
	virtual uint32_t renderPixel(int i);
};
