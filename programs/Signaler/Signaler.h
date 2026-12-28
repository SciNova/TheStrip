#ifndef SIGNALER_H
#define SIGNALER_H

#include "Program.h"
#include "Command.h"

class Signaler : public Program {
private:
	enum class TurnState {
		NONE,
		LEFT,
		RIGHT,
		HAZARD,
	};

	TurnState turnState = TurnState::NONE;
	float snakePhase = 0.0f;
	bool brakeOn = false;
	bool reverseOn = false;
	uint32_t reverseBeepTime = 0;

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

	void loop();
	void command(uint8_t pad, Command command);
};

#endif
