#include "World2D.h"

World2D::World2D(float width, float depth, bool wrapsX, bool wrapsZ) {
	this->width = width;
	this->depth = depth;
	this->wrapsX = wrapsX;
	this->wrapsZ = wrapsZ;
}
