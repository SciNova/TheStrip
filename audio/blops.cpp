#include "blops.h"

#include "crowd_cheering.h"
#include "crowd_booing.h"

const Blop blops[] = {
	// SUCCESS
	{ sizeof(crowd_cheering) / sizeof(int16_t), crowd_cheering },
	// FAILURE
	{ sizeof(crowd_booing) / sizeof(int16_t), crowd_booing },
	// HIT
	{ 0, nullptr },
	// MISS
	{ 0, nullptr },
	// SPAWN
	{ 0, nullptr },
	// WARNING
	{ 0, nullptr },
	// SHOOT
	{ 0, nullptr },
	// EXPLOSION
	{ 0, nullptr },
	// TICK
	{ 0, nullptr },
	// CHECKPOINT
	{ 0, nullptr },
};
