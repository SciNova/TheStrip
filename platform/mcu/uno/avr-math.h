#ifndef AVR_MATH_H
#define AVR_MATH_H

#include <math.h>

#undef fabsf
static inline float fabsf(float x) {
	return fabs(x);
}

#undef floorf
static inline float floorf(float x) {
	return floor(x);
}

#undef ceilf
static inline float ceilf(float x) {
	return ceil(x);
}

#undef truncf
static inline float truncf(float x) {
	return trunc(x);
}

#undef roundf
static inline float roundf(float x) {
	return round(x);
}

#undef sinf
static inline float sinf(float x) {
	return sin(x);
}

#undef cosf
static inline float cosf(float x) {
	return cos(x);
}

#undef tanf
static inline float tanf(float x) {
	return tan(x);
}

#undef asinf
static inline float asinf(float x) {
	return asin(x);
}

#undef acosf
static inline float acosf(float x) {
	return acos(x);
}

#undef atanf
static inline float atanf(float x) {
	return atan(x);
}

#undef sinhf
static inline float sinhf(float x) {
	return sinh(x);
}

#undef coshf
static inline float coshf(float x) {
	return cosh(x);
}

#undef tanhf
static inline float tanhf(float x) {
	return tanh(x);
}

#undef expf
static inline float expf(float x) {
	return exp(x);
}

#undef logf
static inline float logf(float x) {
	return log(x);
}

#undef log10f
static inline float log10f(float x) {
	return log10(x);
}

#undef cbrtf
static inline float cbrtf(float x) {
	return cbrt(x);
}

#undef fmodf
static inline float fmodf(float x, float y) {
	return fmod(x, y);
}

#undef hypotf
static inline float hypotf(float x, float y) {
	return hypot(x, y);
}

#undef powf
static inline float powf(float x, float y) {
	return pow(x, y);
}

#undef atan2f
static inline float atan2f(float y, float x) {
	return atan2(y, x);
}

#endif
