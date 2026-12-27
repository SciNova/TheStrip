#include "audio.h"

#include "CROWD_CHEERING.h"
#include "CROWD_BOOING.h"

struct Audio audio;

void audio_init() {
	audio.clips[0].size = sizeof(CROWD_CHEERING);
	audio.clips[0].data = CROWD_CHEERING;
	audio.clips[1].size = sizeof(CROWD_BOOING);
	audio.clips[1].data = CROWD_BOOING;
}
