#include "App.h"

#include <math.h>

App::App() {
	time = 0;
	delta = 0;
	pixels = nullptr;
	resolution = RESOLUTION;
}

void App::clear() {
	for (uint32_t i = 0; i < resolution; i++) {
		pixels[i] = 0;
	}
}

void App::seed(float x) {
}

float App::rnd() {
}

float App::floor(float x) {
	return floorf(x);
}

float App::ceil(float x) {
	return ceilf(x);
}

float App::trunc(float x) {
	return truncf(x);
}

float App::mod(float x, float y) {
	return fmodf(x, y);
}

float App::hypot(float x, float y) {
	return hypotf(x, y);
}

float App::sin(float x) {
	return sinf(x);
}

float App::cos(float x) {
	return cosf(x);
}

float App::tan(float x) {
	return tanf(x);
}

float App::asin(float x) {
	return asinf(x);
}

float App::acos(float x) {
	return acosf(x);
}

float App::atan(float x) {
	return atanf(x);
}

float App::atan2(float y, float x) {
	return atan2f(y, x);
}

float App::sinh(float x) {
	return sinhf(x);
}

float App::cosh(float x) {
	return coshf(x);
}

float App::tanh(float x) {
	return tanhf(x);
}

float App::exp(float x) {
	return expf(x);
}

float App::log(float x) {
	return logf(x);
}

float App::log10(float x) {
	return log10f(x);
}

float App::pow(float x, float y) {
	return powf(x, y);
}

float App::sqrt(float x) {
	return sqrtf(x);
}

float App::cbrt(float x) {
	return cbrtf(x);
}
