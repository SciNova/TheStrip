#include "Sign.h"

#include "Color.h"

#define SNAKE_CYCLE_DURATION 0.5f

void Sign::setMode(SignMode m) {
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
	float dt = delta * 0.000001f;

	bool animated = mode == SignMode::LEFT || mode == SignMode::RIGHT || mode == SignMode::HAZARD;
	if (animated) {
		snakePhase += dt / SNAKE_CYCLE_DURATION;
		if (snakePhase >= 1.0f) {
			snakePhase -= 1.0f;
			playClick();
		}
	} else {
		snakePhase = 0.0f;
	}

	switch (mode) {
		case SignMode::LEFT:
			renderSweepZone(0, resolution, true);
			break;

		case SignMode::RIGHT:
			renderSweepZone(0, resolution, false);
			break;

		case SignMode::HAZARD: {
			int half = resolution / 2;
			renderSweepZone(0, half, true);
			renderSweepZone(half, resolution - half, false);
			break;
		}

		case SignMode::STOP:
			for (uint32_t i = 0; i < resolution; i++)
				pixels[i] = Color::RED;
			break;

		case SignMode::GO:
			for (uint32_t i = 0; i < resolution; i++)
				pixels[i] = Color::GREEN;
			break;
	}
}

void Sign::command(Command command) {
	switch (command) {
		case Command::RIGHT_PRESS:
		case Command::DOWN_PRESS:
			if ((int)mode < SIGN_MODE_COUNT - 1)
				setMode((SignMode)((int)mode + 1));
			break;

		case Command::LEFT_PRESS:
		case Command::UP_PRESS:
			if ((int)mode > 0)
				setMode((SignMode)((int)mode - 1));
			break;

		default:
			break;
	}
}
