#include "BasePlayer1D.h"
#include "../Game.h"
#include <math.h>

BasePlayer1D::BasePlayer1D(Game* game) : BasePlayer(game) {
	location = 0.0;
}

float BasePlayer1D::distance(float location, World* world) {
	float d = this->location - location;
	if (world->wraps) {
		float half = world->size * game->resolution / 2.0;
		d = fmod(fmod(d + half, 2 * half) + 2 * half, 2 * half) - half;
	}
	return fabs(d);
}
