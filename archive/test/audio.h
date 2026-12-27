#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
	uint32_t size;
	const int16_t *data;
} AudioClip;

enum {
	AUDIO_CLIP_CROWD_CHEERING,
	AUDIO_CLIP_CROWD_BOOING,
};

typedef enum {
	WAVEFORM_NONE = 0,
	WAVEFORM_SINUS,
	WAVEFORM_SQUARE,
	WAVEFORM_SAWTOOTH,
	WAVEFORM_NOISE,
	WAVEFORM_CUSTOM,
} WaveformType;

typedef struct {
	WaveformType type;
	float duty_cycle;
	bool loop;
	AudioClip *data;
	bool inverted;
	bool mirrored;
} Waveform;

typedef struct {
	Waveform waveform;
	float frequency;
	uint32_t offset;
	uint32_t position;
} Oscillator;

struct Audio {
	AudioClip clips[2];
};

extern struct Audio audio;

void audio_init();

#endif
