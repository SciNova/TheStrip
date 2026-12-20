#include "application.h"

#include <math.h>

#include "kernal.h"

struct Application application;

#define PLASMA_SPEED 1.8f
#define PLASMA_WARP 0.35f
#define PLASMA_SCALE 1.2f

static const float PLASMA_COLORS[4][3] = {
	{0, 10, 60},
	{20, 70, 160},
	{110, 170, 230},
	{255, 255, 255},
};

static float plasma_value(float x, float t) {
	float warp = PLASMA_WARP * sinf(t * 0.31f + x * 0.5f);
	float v = 0;
	v += sinf(x + warp + t);
	v += sinf(x * 1.7f - t * 0.8f + 2.1f);
	v += sinf(x * 0.46f + t * 1.6f + 4.0f);
	v += sinf((x + warp) * 2.3f - t * 1.1f);
	return v * 0.25f;
}

static void plasma_gradient(float t, float *r, float *g, float *b) {
	float clamped = t < 0 ? 0 : (t > 1 ? 1 : t);
	int segments = 3;
	float scaled = clamped * segments;
	int idx = (int)scaled;
	if (idx > segments - 1)
		idx = segments - 1;
	float frac = scaled - idx;
	const float *a = PLASMA_COLORS[idx];
	const float *c = PLASMA_COLORS[idx + 1];
	*r = a[0] + (c[0] - a[0]) * frac;
	*g = a[1] + (c[1] - a[1]) * frac;
	*b = a[2] + (c[2] - a[2]) * frac;
}

void application_init() {
	application.time = 0;
	application.delta = 0;
	application.delay_time = 0;
	application.phase = 0.0f;
}

void application_loop() {
	application.phase += application.delta * 0.000001f * PLASMA_SPEED;
	float twoPi = (float)M_PI * 2;
	for (uint32_t i = 0; i < kernal.resolution; i++) {
		float x = ((float)i / kernal.resolution) * PLASMA_SCALE * twoPi;
		float v = plasma_value(x, application.phase);
		float r, g, b;
		plasma_gradient((v + 1) * 0.5f, &r, &g, &b);
		kernal.pixels[i].r = (uint8_t)roundf(r);
		kernal.pixels[i].g = (uint8_t)roundf(g);
		kernal.pixels[i].b = (uint8_t)roundf(b);
	}
}
