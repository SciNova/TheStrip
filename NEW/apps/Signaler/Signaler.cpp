#include "Signaler.h"

#include "Color.h"

#define SNAKE_CYCLE_DURATION 0.5f
#define CENTER_FRACTION 0.4f
#define REVERSE_CAP_FRACTION 0.2f
#define REVERSE_BEEP_INTERVAL 1.0f

Signaler::Signaler() {
	centerWidth = (int)(resolution * CENTER_FRACTION + 0.5f);
	leftWidth = (resolution - centerWidth) / 2;
	rightWidth = resolution - centerWidth - leftWidth;
	reverseCapWidth = (int)(centerWidth * REVERSE_CAP_FRACTION + 0.5f);
	if (reverseCapWidth < 1)
		reverseCapWidth = 1;
}

void Signaler::setTurn(TurnState state) {
	turnState = state;
	snakePhase = 0.0f;
}

void Signaler::playClick() {
}

void Signaler::playReverseBeep() {
}

void Signaler::renderTurnZone(int startIndex, int width, bool nearEdgeIsHigh) {
	int litCount = (int)(snakePhase * width);
	for (int i = 0; i < width; i++) {
		int distFromNear = nearEdgeIsHigh ? (width - 1 - i) : i;
		pixels[startIndex + i] = distFromNear < litCount ? Color::ORANGE : Color::BLACK;
	}
}

void Signaler::loop() {
	float dt = delta * 0.000001f;

	if (turnState != TurnState::NONE) {
		snakePhase += dt / SNAKE_CYCLE_DURATION;
		if (snakePhase >= 1.0f) {
			snakePhase -= 1.0f;
			playClick();
		}
	} else {
		snakePhase = 0.0f;
	}

	if (reverseOn) {
		reverseBeepTimer += dt;
		if (reverseBeepTimer >= REVERSE_BEEP_INTERVAL) {
			reverseBeepTimer -= REVERSE_BEEP_INTERVAL;
			playReverseBeep();
		}
	} else {
		reverseBeepTimer = 0.0f;
	}

	bool leftActive = turnState == TurnState::LEFT || turnState == TurnState::HAZARD;
	bool rightActive = turnState == TurnState::RIGHT || turnState == TurnState::HAZARD;

	if (leftActive) {
		renderTurnZone(0, leftWidth, true);
	} else {
		for (int i = 0; i < leftWidth; i++)
			pixels[i] = Color::BLACK;
	}

	int centerStart = leftWidth;
	uint32_t centerColor = brakeOn ? Color::RED : Color::DARK_RED;
	for (int i = 0; i < centerWidth; i++)
		pixels[centerStart + i] = centerColor;

	if (reverseOn) {
		for (int i = 0; i < reverseCapWidth; i++) {
			pixels[centerStart + i] = Color::WHITE;
			pixels[centerStart + centerWidth - 1 - i] = Color::WHITE;
		}
	}

	int rightStart = leftWidth + centerWidth;
	if (rightActive) {
		renderTurnZone(rightStart, rightWidth, false);
	} else {
		for (int i = 0; i < rightWidth; i++)
			pixels[rightStart + i] = Color::BLACK;
	}
}

void Signaler::command(Command command) {
	switch (command) {
		case Command::LEFT_PRESS:
			setTurn(turnState == TurnState::LEFT ? TurnState::NONE : TurnState::LEFT);
			break;

		case Command::RIGHT_PRESS:
			setTurn(turnState == TurnState::RIGHT ? TurnState::NONE : TurnState::RIGHT);
			break;

		case Command::FIRE2_PRESS:
			setTurn(turnState == TurnState::HAZARD ? TurnState::NONE : TurnState::HAZARD);
			break;

		case Command::DOWN_PRESS:
			brakeOn = true;
			break;

		case Command::DOWN_RELEASE:
			brakeOn = false;
			break;

		case Command::UP_PRESS:
			reverseOn = !reverseOn;
			if (!reverseOn)
				reverseBeepTimer = 0.0f;
			break;

		case Command::FIRE_PRESS:
			break;

		case Command::FIRE_RELEASE:
			break;

		default:
			break;
	}
}
