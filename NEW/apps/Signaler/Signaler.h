#ifndef SIGNALER_H
#define SIGNALER_H

#include "App.h"
#include "command.hpp"

enum class TurnState {
	NONE,
	LEFT,
	RIGHT,
	HAZARD,
};

class Signaler : public App {
private:
	TurnState turnState = TurnState::NONE;
	float snakePhase = 0.0f;
	bool brakeOn = false;
	bool reverseOn = false;
	float reverseBeepTimer = 0.0f;

	int centerWidth;
	int leftWidth;
	int rightWidth;
	int reverseCapWidth;

	void setTurn(TurnState state);
	void playClick();
	void playReverseBeep();
	void renderTurnZone(int startIndex, int width, bool nearEdgeIsHigh);

public:
	Signaler();

	void loop() override;
	void command(Command command) override;
};

#endif
