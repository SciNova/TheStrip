#include "vca.h"

void vca_render(VCA *vca) {
	float gain = 1.0f + vca->control * vca->amount * VOLUME_RANGE;
	vca->audio_out = vca->audio_in * gain;
}
