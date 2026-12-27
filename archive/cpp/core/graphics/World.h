#pragma once

#include "BaseWorld.h"

class World : public BaseWorld {
public:
	float size;
	bool wraps;

	World(float size, bool wraps);
};
