#pragma once

#include "BasePlayer.h"
#include "World2D.h"

class BasePlayer2D : public BasePlayer {
public:
	float z;
	float x;
	float rotation;

	BasePlayer2D(Game* game);

	float distance(float z, float x, World2D* world);
	float direction(float z, float x);
};
