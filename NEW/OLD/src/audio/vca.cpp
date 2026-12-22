#include "vca.hpp"

void VCA::render() {
	float gain = 1.0f + control * amount * VOLUME_RANGE;
	audio_out = audio_in * gain;
}
