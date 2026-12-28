#ifndef YELLOW_DOT_H
#define YELLOW_DOT_H

#include "config.h"
#include "Game.h"
#include "Command.h"

// The yellow dot eats pellets while four ghosts hunt it, each in its own way;
// a magic pellet turns the hunt around for five seconds. Ten levels, more magic pellets each.
class YellowDot : public Game {
private:
	enum class Kind {
		BLINKY,
		PINKY,
		INKY,
		CLYDE,
	};

	enum Pellet {
		NONE,
		PELLET,
		MAGIC,
	};

	struct Actor {
		int position = 0;
		bool reverse = false;
		float speed = 0.0f;
		float accumulator = 0.0f;

		void update(float dt);
	};

	struct Ghost : Actor {
		Kind kind;
		bool alive = true;
		int frightenedTarget = 0;
		bool wasFrightened = false;
		bool elroy = false;
	};

	static constexpr int LEVELS = 10;
	static constexpr int GAP = 3;
	static constexpr int START_MAGIC = 2;
	static constexpr int END_MAGIC = 6;
	static constexpr uint32_t POWER_UP_DURATION = 5000000;
	static constexpr float PLAYER_SPEED = 20.0f;
	static constexpr float GHOST_SPEED = 14.0f;
	static constexpr int ELROY_START_THRESHOLD = 8;
	static constexpr int ELROY_END_THRESHOLD = 3;
	static constexpr float ELROY_MULTIPLIER = 1.5f;

	Pellet maze[RESOLUTION];
	Actor player;
	Ghost ghosts[4];
	bool poweredUp = false;
	uint32_t powerUpEndTime = 0;
	bool moveUp = false;
	bool moveDown = false;
	int lives = 3;
	bool pendingLevel = false;
	bool pendingRestart = false;

	float progress();
	int pelletsLeft();
	void updateGhost(Ghost &ghost, float dt);
	void moveToward(Ghost &ghost, int target, float dt);
	void updateMovement();
	void render();

public:
	YellowDot();
	void buildLevel();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
