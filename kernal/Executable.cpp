#include "Executable.h"

#include <math.h>

#include "../programs/Bleep.h"
#include "../programs/Blop.h"
#include "PhonMaster.h"
#include "config.h"
#include "kernal.h"

Executable::Executable() {
	create = nullptr;
	loop = nullptr;
	destroy = nullptr;
	command = nullptr;
	time = 0;
	delta = 0;
	delayTime = 0;
	pixels = nullptr;
	resolution = kernal.resolution;
}

void Executable::clear() {
	for (uint32_t i = 0; i < resolution; i++) {
		pixels[i] = 0;
	}
}

void Executable::play(Sound sound) {
	if (!kernal.bleeps)
		return;
	const Blop *blop = kernal.blops ? &kernal.blops[(int)sound] : nullptr;
	play(kernal.bleeps[(int)sound], blop);
}

void Executable::play(const Bleep &bleep, const Blop *blop) {
	if (kernal.theme == Kernal::Theme::MODERN && blop && blop->size)
		play(blop);
	else
		play(bleep);
}

void Executable::play(const Bleep &bleep) {
	phonMaster.play(bleep, time);
}

void Executable::play(const Blop *blop) {
	if (kernal.theme == Kernal::Theme::MODERN && blop)
		phonMaster.play(*blop, time);
}

void Executable::seed(float x) {
	SEED(x);
}

float Executable::rnd() {
	return RANDOM();
}

uint32_t Executable::hsvToRgb(float h, float s, float v) {
	h = h * 6.0f;
	int i = (int)floorf(h);
	float f = h - i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - f * s);
	float t = v * (1.0f - (1.0f - f) * s);
	float r, g, b;
	switch (((i % 6) + 6) % 6) {
		case 0: r = v; g = t; b = p; break;
		case 1: r = q; g = v; b = p; break;
		case 2: r = p; g = v; b = t; break;
		case 3: r = p; g = q; b = v; break;
		case 4: r = t; g = p; b = v; break;
		default: r = v; g = p; b = q; break;
	}
	return ((uint32_t)(r * 255.0f) << 16) | ((uint32_t)(g * 255.0f) << 8) | (uint32_t)(b * 255.0f);
}

// the dark version of a color, like DARK_RED for RED: the average of the CSS dark/bright pairs
#define DARKER 0.62f

static uint32_t scaled(uint32_t color, float factor) {
	uint32_t result = 0;
	for (int shift = 0; shift <= 16; shift += 8) {
		uint32_t channel = (uint32_t)(((color >> shift) & 0xFF) * factor + 0.5f);
		result |= (channel > 0xFF ? 0xFF : channel) << shift;
	}
	return result;
}

uint32_t Executable::darker(uint32_t color) {
	return scaled(color, DARKER);
}

// the bright version of a dark color, the exact opposite of darker()
uint32_t Executable::brighter(uint32_t color) {
	return scaled(color, 1.0f / DARKER);
}

float Executable::abs(float x) {
	return fabsf(x);
}

float Executable::floor(float x) {
	return floorf(x);
}

float Executable::ceil(float x) {
	return ceilf(x);
}

float Executable::trunc(float x) {
	return truncf(x);
}

float Executable::round(float x) {
	float whole = floorf(x);
	return x - whole >= 0.5f ? whole + 1.0f : whole;
}

float Executable::mod(float x, float y) {
	return fmodf(x, y);
}

float Executable::min(float x, float y) {
	return x < y ? x : y;
}

float Executable::max(float x, float y) {
	return x > y ? x : y;
}

float Executable::hypot(float x, float y) {
	return hypotf(x, y);
}

float Executable::sin(float x) {
	return sinf(x);
}

float Executable::cos(float x) {
	return cosf(x);
}

float Executable::tan(float x) {
	return tanf(x);
}

float Executable::asin(float x) {
	return asinf(x);
}

float Executable::acos(float x) {
	return acosf(x);
}

float Executable::atan(float x) {
	return atanf(x);
}

float Executable::atan2(float y, float x) {
	return atan2f(y, x);
}

float Executable::sinh(float x) {
	return sinhf(x);
}

float Executable::cosh(float x) {
	return coshf(x);
}

float Executable::tanh(float x) {
	return tanhf(x);
}

#ifndef __AVR__
float Executable::asinh(float x) {
	return asinhf(x);
}

float Executable::acosh(float x) {
	return acoshf(x);
}

float Executable::atanh(float x) {
	return atanhf(x);
}
#endif

float Executable::exp(float x) {
	return expf(x);
}

float Executable::log(float x) {
	return logf(x);
}

#ifndef __AVR__
float Executable::log2(float x) {
	return log2f(x);
}
#endif

float Executable::log10(float x) {
	return log10f(x);
}

float Executable::pow(float x, float y) {
	return powf(x, y);
}

float Executable::sqrt(float x) {
	return sqrtf(x);
}

float Executable::cbrt(float x) {
	return cbrtf(x);
}
