#include <stdio.h>
#include "core/System.h"
#include "core/audio/Audio.h"
#include "core/audio/SystemSound.h"

System sys;
Audio audio(sys);
int sampleIndex = 0;

void setup() {
	printf("rendering 200 samples of SystemSound::TICK (NOISE, 7000Hz, 15ms duration)...\n");
	audio.playSynth(&SystemSound::TICK);
}

void loop() {
	if (sampleIndex >= 200) {
		return;
	}
	float sample = audio.render();
	if (sampleIndex < 10 || sampleIndex % 20 == 0) {
		printf("sample[%3d] = %f\n", sampleIndex, sample);
	}
	sampleIndex++;
}

#if !defined(ARDUINO)
int main() {
	setup();
	while (sampleIndex < 200) {
		loop();
	}
	return 0;
}
#endif
