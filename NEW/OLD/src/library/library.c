#include "library.h"

#include "library/CROWD_CHEERING.h"
#include "library/CROWD_BOOING.h"

struct Library library = {
	.sounds = {
		{ sizeof(CROWD_CHEERING) / sizeof(int16_t), CROWD_CHEERING },
		{ sizeof(CROWD_BOOING) / sizeof(int16_t), CROWD_BOOING },
	},
};
