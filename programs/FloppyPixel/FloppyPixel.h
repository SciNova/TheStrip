#ifndef FLOPPYPIXEL_H
#define FLOPPYPIXEL_H

#include "Game.h"
#include "Command.h"

class FloppyPixel : public Game {
private:
	struct Bird {
		float position = 0.0f;
		float speed = 0.0f;

		void boost();
		void update(FloppyPixel &game);
	};

	struct Terrain {
		float height = 0.0f;
		float baseHeight = 0.0f;
		float fluctuation = 0.0f;
		float speed = 0.0f;

		void update(FloppyPixel &game);
	};

	Bird bird;
	Terrain topTerrain;
	Terrain bottomTerrain;

	float gap = 0.5f;
	float gapPosition = 0.5f;
	float fluctuation = 0.1f;

public:
	FloppyPixel();

	void loop();
	void command(uint8_t pad, Command command);
};

#endif
