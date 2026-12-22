#ifndef SIGN_H
#define SIGN_H

#include "App.h"
#include "command.hpp"

enum class SignMode {
	LEFT,
	RIGHT,
	HAZARD,
	STOP,
	GO,
};

constexpr int SIGN_MODE_COUNT = 5;

class Sign : public App {
private:
	SignMode mode = SignMode::LEFT;
	float snakePhase = 0.0f;

	void setMode(SignMode mode);
	void playClick();
	void renderSweepZone(int startIndex, int width, bool nearEdgeIsHigh);

public:
	void loop() override;
	void command(Command command) override;
};

#endif
