#pragma once

#include "BasePlayer.h"
#include "World.h"

class BasePlayer1D : public BasePlayer {
public:
	float location;

	BasePlayer1D(Game* game);

	float distance(float location, World* world);
};
