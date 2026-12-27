#ifndef FLAPPYBIRD_H
#define FLAPPYBIRD_H

#include "Game.h"
#include "Command.h"

class FlappyBird : public Game {
private:
	struct Bird {
		float position = 0.0f;
		float speed = 0.0f;

		void boost();
		void update(FlappyBird &game);
	};

	struct Terrain {
		float height = 0.0f;
		float baseHeight = 0.0f;
		float fluctuation = 0.0f;
		float speed = 0.0f;

		void update(FlappyBird &game);
	};

	Bird bird;
	Terrain topTerrain;
	Terrain bottomTerrain;

	float gap = 0.5f;
	float gapPosition = 0.5f;
	float fluctuation = 0.1f;

public:
	FlappyBird();

	void loop();
	void command(Command command);
};

#endif
