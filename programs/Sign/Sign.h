#ifndef SIGN_H
#define SIGN_H

#include "Program.h"
#include "Command.h"

class Sign : public Program {
private:
	enum class Mode {
		LEFT,
		RIGHT,
		HAZARD,
		STOP,
		GO,
	};

	static constexpr int SIGN_MODE_COUNT = 5;

	Mode mode = Mode::LEFT;
	float snakePhase = 0.0f;

	void setMode(Mode mode);
	void playClick();
	void renderSweepZone(int startIndex, int width, bool nearEdgeIsHigh);

public:
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
