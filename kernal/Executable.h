#ifndef EXECUTABLE_H
#define EXECUTABLE_H

#include <stdint.h>

enum class Sound;
class Bleep;
class Blop;

class Executable {
public:
	void (*create)(void);
	void (*loop)(void);
	void (*destroy)(void);
	void (*command)(uint8_t pad, uint8_t command);

	uint32_t time;
	uint32_t delta;
	uint32_t delayTime;
	uint32_t *pixels;
	uint32_t resolution;

	Executable();

	void clear();

	void play(Sound sound);
	void play(const Bleep &bleep, const Blop *blop);
	void play(const Bleep &bleep);
	void play(const Blop *blop);

	void seed(float x);
	float rnd();

	uint32_t hsvToRgb(float h, float s, float v);
	uint32_t darker(uint32_t color);
	uint32_t brighter(uint32_t color);

	float abs(float x);
	float floor(float x);
	float ceil(float x);
	float trunc(float x);
	float round(float x);
	float mod(float x, float y);
	float min(float x, float y);
	float max(float x, float y);
	float hypot(float x, float y);

	float sin(float x);
	float cos(float x);
	float tan(float x);
	float asin(float x);
	float acos(float x);
	float atan(float x);
	float atan2(float y, float x);
	float sinh(float x);
	float cosh(float x);
	float tanh(float x);
	float asinh(float x);
	float acosh(float x);
	float atanh(float x);

	float exp(float x);
	float log(float x);
	float log2(float x);
	float log10(float x);
	float pow(float x, float y);
	float sqrt(float x);
	float cbrt(float x);
};

#endif
