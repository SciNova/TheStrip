#ifndef FLAPPYBIRD_H
#define FLAPPYBIRD_H

#include "App.h"
#include "command.hpp"

struct Bird {
	float position = 0.0f;
	float speed = 0.0f;
};

struct Terrain {
	float height = 0.0f;
	float baseHeight = 0.0f;
	float fluctuation = 0.0f;
	float speed = 0.0f;
};

class FlappyBird : public App {
private:
	Bird bird;
	Terrain topTerrain;
	Terrain bottomTerrain;

	float gap = 0.5f;
	float gapPosition = 0.5f;
	float fluctuation = 0.1f;

public:
	FlappyBird();

	void loop() override;
	void command(Command command) override;
};

#endif
