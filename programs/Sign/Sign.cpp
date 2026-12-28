#include "Sign.h"

#include "Color.h"

#define SNAKE_CYCLE_DURATION 0.5f

void Sign::setMode(Mode m) {
	mode = m;
	snakePhase = 0.0f;
}

void Sign::playClick() {
}

void Sign::renderSweepZone(int startIndex, int width, bool nearEdgeIsHigh) {
	int litCount = (int)(snakePhase * width);
	for (int i = 0; i < width; i++) {
		int distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
		pixels[startIndex + i] = distFromNear < litCount ? Color::ORANGE : Color::BLACK;
	}
}

void Sign::loop() {
	bool animated = mode == Mode::LEFT || mode == Mode::RIGHT || mode == Mode::HAZARD;
	if (animated) {
		snakePhase += delta / SNAKE_CYCLE_DURATION / 1000000;
		if (snakePhase >= 1.0f) {
			snakePhase -= 1.0f;
			playClick();
		}
	} else {
		snakePhase = 0.0f;
	}

	switch (mode) {
		case Mode::LEFT:
			renderSweepZone(0, resolution, true);
			break;

		case Mode::RIGHT:
			renderSweepZone(0, resolution, false);
			break;

		case Mode::HAZARD: {
			int half = resolution / 2;
			renderSweepZone(0, half, true);
			renderSweepZone(half, resolution - half, false);
			break;
		}

		case Mode::STOP:
			for (uint32_t i = 0; i < resolution; i++)
				pixels[i] = Color::RED;
			break;

		case Mode::GO:
			for (uint32_t i = 0; i < resolution; i++)
				pixels[i] = Color::GREEN;
			break;
	}
}

void Sign::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::RIGHT_PRESS:
		case Command::DOWN_PRESS:
			if ((int)mode < SIGN_MODE_COUNT - 1)
				setMode((Mode)((int)mode + 1));
			break;

		case Command::LEFT_PRESS:
		case Command::UP_PRESS:
			if ((int)mode > 0)
				setMode((Mode)((int)mode - 1));
			break;

		default:
			break;
	}
}
