#include "Audio.h"

#include "CROWD_CHEERING.h"
#include "CROWD_BOOING.h"

const Audible audio[] = {
	{ sizeof(CROWD_CHEERING) / sizeof(int16_t), CROWD_CHEERING },
	{ sizeof(CROWD_BOOING) / sizeof(int16_t), CROWD_BOOING },
};
