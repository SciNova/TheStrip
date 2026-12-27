#include "Widget.h"
#include "../Game.h"
#include <math.h>

Widget::Widget(Game* game, int location, int size, bool inverted, float fade) {
	this->game = game;
	this->location = location;
	this->size = size;
	this->inverted = inverted;
	this->fade = fade;
	state = WidgetState::OFF;
	timestamp = 0.0;
	startTime = 0.0;
	alpha = 0.0;
	blend = false;
}

void Widget::start() {
	startTime = game->time;
}

void Widget::show() {
	state = WidgetState::ON;
	alpha = 1.0;
	start();
}

void Widget::hide() {
	state = WidgetState::OFF;
	alpha = 0.0;
}

void Widget::fadeIn() {
	state = WidgetState::FADE_IN;
	timestamp = game->time;
}

void Widget::fadeOut() {
	state = WidgetState::FADE_OUT;
	timestamp = game->time;
}

void Widget::update() {
	if (state == WidgetState::OFF || state == WidgetState::ON) {
		return;
	}

	float elapsed = game->time - timestamp;
	float t = fmin(elapsed / fade, 1.0);

	if (state == WidgetState::FADE_IN) {
		alpha = t;
		if (t >= 1.0) {
			state = WidgetState::ON;
			start();
		}
	} else {
		alpha = 1.0 - t;
		if (t >= 1.0) {
			state = WidgetState::OFF;
		}
	}

	render();
}

void Widget::render() {
	int step = inverted ? -1 : 1;

	for (int i = 0; i < size; i++) {
		int pos = location + i * step;
		if (pos < 0 || pos >= game->resolution) {
			continue;
		}

		uint32_t value = renderPixel(i);
		if (blend) {
			game->blend(pos, value, alpha);
		} else {
			game->pixels[pos] = value;
		}
	}
}

uint32_t Widget::renderPixel(int i) {
	return 0x000000;
}
