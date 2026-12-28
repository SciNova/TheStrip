#ifndef DARTS_H
#define DARTS_H

#include "Game.h"
#include "Command.h"

// A needle sweeps across a dartboard; FIRE starts it and FIRE again throws a dart
// where it is. Four darts a level, twelve levels, a smaller board and a faster needle each level.
class Darts : public Game {
private:
	enum class Phase {
		IDLE,
		PLAY,
		COMPLETE,
	};

	static constexpr int LEVELS = 12;
	static constexpr int DARTS_PER_LEVEL = 4;
	static constexpr int RINGS = 4;
	static constexpr float BOARD_SIZE = 0.5f;
	static constexpr float START_SCALE = 1.0f;
	static constexpr float END_SCALE = 0.4f;
	static constexpr float START_SPEED = 1.8f;
	static constexpr float END_SPEED = 3.5f;
	static constexpr float EASE_POWER = 2.5f;
	static constexpr float BAR_SIZE = 0.2f;

	static const float RADII[RINGS];
	static const int SCORES[RINGS];

	uint32_t colors[RINGS];
	Phase phase = Phase::IDLE;
	int throwsLeft = DARTS_PER_LEVEL;
	int score = 0;
	int thrown = 0;
	float needle = 0.0f;
	float needlePhase = 0.0f;
	bool sweeping = false;

	float eased();
	float halfWidth();
	int hit(float position);
	void throwDart();
	void renderBoard();
	void renderBar(int value, int maxValue, uint32_t color, bool fromEnd);
	void render();

public:
	Darts();
	void buildLevel();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
