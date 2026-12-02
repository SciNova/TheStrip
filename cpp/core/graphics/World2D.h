#pragma once

#include "BaseWorld.h"

class World2D : public BaseWorld {
public:
	float width;
	float depth;
	bool wrapsX;
	bool wrapsZ;

	World2D(float width, float depth, bool wrapsX, bool wrapsZ);
};
