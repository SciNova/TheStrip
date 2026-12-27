#include "System.h"

System::System(uint8_t resolution) : strip(resolution) {
	game = nullptr;
	for (int i = 0; i < Audio::CHANNELS; i++) {
		sounds[i] = nullptr;
	}
	audio.sounds = sounds;
}
