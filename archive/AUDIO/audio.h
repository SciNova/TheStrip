#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>
#include <stdint.h>

#include "kernal.h"

#define POLYPHONY 10

#define VOLUME_RANGE 1.0f
#define DUTY_CYCLE_RANGE 0.5f
#define PHASE_RANGE 0.5f
#define FREQUENCY_RANGE 1.0f

#define BUFFER_DURATION 4000
#define BUFFER_SIZE (BUFFER_DURATION * SAMPLERATE / 1000000)

typedef int16_t AudioFrame;

typedef struct {
	uint32_t size;
	const AudioFrame *data;
} AudioClip;

typedef enum {
	WAVEFORM_NONE = 0,
	WAVEFORM_SINUS,
	WAVEFORM_SQUARE,
	WAVEFORM_SAWTOOTH,
	WAVEFORM_NOISE,
	WAVEFORM_CUSTOM,
} WaveformType;

typedef enum {
	EFFECT_NONE = 0,
	EFFECT_VOLUME,
	EFFECT_FREQUENCY,
	EFFECT_DUTY_CYCLE,
	EFFECT_PHASE,
	EFFECT_FILTER,
} EffectType;

typedef struct {
	struct {
		WaveformType type;
		AudioClip *data;
	} waveform;
	struct {
		EffectType effect;
		float amount;
		struct {
			WaveformType type;
			AudioClip *data;
		} waveform;
		float frequency;
	} effect;
} Sound;

typedef struct {
	Sound sound;
	float frequency;
	uint32_t start;
} SoundInstance;

typedef struct {
	float phase;
	float frequency;
	float control;
	float amount;
	float value;
} VCO;

struct Audio {
	SoundInstance sounds[POLYPHONY];
	AudioFrame buffer[BUFFER_SIZE * 2];
	uint32_t head;
	uint32_t tail;
};

extern struct Audio audio;

void vco_render(VCO *vco);
float sound_render(SoundInstance *sound);
void audio_render();
void audio_push(AudioFrame sample);
AudioFrame audio_consume();

#endif
