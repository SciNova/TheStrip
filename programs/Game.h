#ifndef GAME_H
#define GAME_H

#include "Program.h"

// A program with levels. level is 0 until the game starts, then 1, 2, 3...
// Nobody loses: a missed level is played again, a cleared one moves on.
class Game : public Program {
public:
	uint32_t level = 0;
	uint32_t levelTime = 0;

	// plays the current level: the first time, it builds level 0 and then level 1
	void playLevel() {
		if (level == 0) {
			buildLevel();
			level = 1;
		}
		buildLevel();
		levelTime = 0;
	}

	// every game's loop() calls this first
	void loop() {
		levelTime += delta;
	}

	void nextLevel() {
		level++;
		playLevel();
	}

	// the game sets up the current level here
	virtual void buildLevel() {
	}
};

#endif
