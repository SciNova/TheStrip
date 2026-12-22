#ifndef VCA_H
#define VCA_H

#define VOLUME_RANGE 1.0f

typedef struct {
	float audio_in;
	float control;
	float amount;
	float audio_out;
} VCA;

void vca_render(VCA *vca);

#endif
