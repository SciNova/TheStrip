#include "MoodLight.hpp"

#include <math.h>

#include "application.hpp"
#include "kernal.hpp"

#define FADE_DURATION 1000000u // microseconds
#define THEME_FADE_DURATION 1.5f // seconds
#define RAMP_SPEED 0.5f
#define SPEED_STEP 0.1f
#define SPEED_MIN 0.0f
#define SPEED_MAX 2.0f
#define SPEED_RAMP_SPEED 2.0f

static const float OCEAN_COLORS[4][3] = {
	{0, 10, 60},
	{20, 70, 160},
	{110, 170, 230},
	{255, 255, 255},
};

static const float NATURE_COLORS[4][3] = {
	{8, 45, 18},
	{30, 115, 55},
	{110, 125, 80},
	{196, 155, 110},
};

static const float FIRE_COLORS[4][3] = {
	{60, 0, 0},
	{180, 30, 0},
	{255, 120, 0},
	{255, 200, 40},
};

static float smoothstep(float t) {
	return t * t * (3.0f - 2.0f * t);
}

static void hsvToRgb(float h, float s, float v, float &r, float &g, float &b) {
	h = h * 6.0f;
	int i = (int)floorf(h);
	float f = h - i;
	float p = v * (1.0f - s);
	float q = v * (1.0f - f * s);
	float t = v * (1.0f - (1.0f - f) * s);
	switch (((i % 6) + 6) % 6) {
		case 0: r = v; g = t; b = p; break;
		case 1: r = q; g = v; b = p; break;
		case 2: r = p; g = v; b = t; break;
		case 3: r = p; g = q; b = v; break;
		case 4: r = t; g = p; b = v; break;
		default: r = v; g = p; b = q; break;
	}
}

PlasmaTheme::PlasmaTheme(float scale, const float colors[][3], int colorCount) {
	this->scale = scale;
	this->colors = colors;
	this->colorCount = colorCount;
}

float PlasmaTheme::value(float pos) {
	const float twoPi = (float)M_PI * 2.0f;
	float x = pos * this->scale * twoPi;
	float t = this->phase;
	float warp = WARP * sinf(t * 0.31f + x * 0.5f);
	float v = 0.0f;
	v += sinf(x + warp + t);
	v += sinf(x * 1.7f - t * 0.8f + 2.1f);
	v += sinf(x * 0.46f + t * 1.6f + 4.0f);
	v += sinf((x + warp) * 2.3f - t * 1.1f);
	return v * 0.25f;
}

void PlasmaTheme::gradient(float t, float &r, float &g, float &b) {
	float clamped = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
	int segments = this->colorCount - 1;
	float scaled = clamped * segments;
	int idx = (int)scaled;
	if (idx > segments - 1)
		idx = segments - 1;
	float frac = scaled - idx;
	const float *a = this->colors[idx];
	const float *c = this->colors[idx + 1];
	r = a[0] + (c[0] - a[0]) * frac;
	g = a[1] + (c[1] - a[1]) * frac;
	b = a[2] + (c[2] - a[2]) * frac;
}

void PlasmaTheme::update(float deltaSeconds, float gameSpeed) {
	this->phase += deltaSeconds * gameSpeed * PlasmaTheme::SPEED;
}

void PlasmaTheme::colorAt(float pos, float &r, float &g, float &b) {
	float v = this->value(pos);
	this->gradient((v + 1.0f) * 0.5f, r, g, b);
}

MoodLight::MoodLight() :
	oceanTheme(1.2f, OCEAN_COLORS, 4),
	natureTheme(2.4f, NATURE_COLORS, 4),
	fireTheme(5.5f, FIRE_COLORS, 4) {
}

PlasmaTheme *MoodLight::themeFor(MoodLightMode m) {
	switch (m) {
		case MoodLightMode::OCEAN: return &this->oceanTheme;
		case MoodLightMode::NATURE: return &this->natureTheme;
		case MoodLightMode::FIRE: return &this->fireTheme;
		default: return nullptr;
	}
}

void MoodLight::modeColor(MoodLightMode m, float pos, float &r, float &g, float &b) {
	if (m == MoodLightMode::WHITE) {
		float coolR = 0.8f, coolG = 0.8f, coolB = 1.0f;
		float warmR = 1.0f, warmG = 0.6f, warmB = 0.2f;
		float t = this->temperature;
		r = (coolR + t * (warmR - coolR)) * 255.0f;
		g = (coolG + t * (warmG - coolG)) * 255.0f;
		b = (coolB + t * (warmB - coolB)) * 255.0f;
		return;
	}
	if (m == MoodLightMode::COLOR) {
		hsvToRgb(this->hue, 1.0f, 1.0f, r, g, b);
		r *= 255.0f;
		g *= 255.0f;
		b *= 255.0f;
		return;
	}
	this->themeFor(m)->colorAt(pos, r, g, b);
}

void MoodLight::switchMode() {
	this->fadeFromMode = this->mode;
	if (this->mode == MoodLightMode::FIRE) {
		this->mode = MoodLightMode::WHITE;
	} else {
		this->mode = (MoodLightMode)((int)this->mode + 1);
	}
	this->fadeProgress = 0.0f;
	this->fading = true;
}

void MoodLight::levelPressed() {
	uint32_t now = application.time;
	if (this->brightnessFade) {
		this->brightnessFadeStart = this->brightness;
		this->brightnessFadeTarget = this->brightnessFadeTarget == 1.0f ? 0.0f : 1.0f;
		this->brightnessFadeStartTime = now;
	} else {
		this->brightnessFade = true;
		this->brightnessFadeStartTime = now;
		this->brightnessFadeStart = this->brightness;
		this->brightnessFadeTarget = this->brightness < 1.0f ? 1.0f : 0.0f;
	}
}

void MoodLight::updateBrightnessFade() {
	if (!this->brightnessFade)
		return;
	uint32_t now = application.time;
	uint32_t elapsed = now - this->brightnessFadeStartTime;
	if (elapsed >= FADE_DURATION) {
		this->brightness = this->brightnessFadeTarget;
		this->brightnessFade = false;
	} else {
		float t = (float)elapsed / FADE_DURATION;
		this->brightness = this->brightnessFadeStart + (this->brightnessFadeTarget - this->brightnessFadeStart) * t;
	}
}

void MoodLight::updateRamps() {
	float dt = application.delta * 0.000001f;

	if (this->brightnessRampDirection != 0) {
		this->brightnessFade = false;
		this->brightness += this->brightnessRampDirection * RAMP_SPEED * dt;
		this->brightness = this->brightness < 0.0f ? 0.0f : (this->brightness > 1.0f ? 1.0f : this->brightness);
	}

	if (this->modeRampDirection != 0) {
		if (this->mode == MoodLightMode::WHITE) {
			this->temperature += this->modeRampDirection * RAMP_SPEED * dt;
			this->temperature = this->temperature < 0.0f ? 0.0f : (this->temperature > 1.0f ? 1.0f : this->temperature);
		} else if (this->mode == MoodLightMode::COLOR) {
			this->hue += this->modeRampDirection * RAMP_SPEED * dt;
			this->hue = fmodf(fmodf(this->hue, 1.0f) + 1.0f, 1.0f);
		} else {
			this->speed += this->modeRampDirection * SPEED_RAMP_SPEED * dt;
			this->speed = this->speed < SPEED_MIN ? SPEED_MIN : (this->speed > SPEED_MAX ? SPEED_MAX : this->speed);
		}
	}
}

void MoodLight::levelStep(int direction) {
	this->brightnessFade = false;
	this->brightness += direction / 100.0f;
	this->brightness = this->brightness < 0.0f ? 0.0f : (this->brightness > 1.0f ? 1.0f : this->brightness);
}

void MoodLight::modeStep(int direction) {
	if (this->mode == MoodLightMode::WHITE) {
		this->temperature += direction / 50.0f;
		this->temperature = this->temperature < 0.0f ? 0.0f : (this->temperature > 1.0f ? 1.0f : this->temperature);
	} else if (this->mode == MoodLightMode::COLOR) {
		this->hue += direction / 360.0f;
		this->hue = fmodf(fmodf(this->hue, 1.0f) + 1.0f, 1.0f);
	} else {
		this->speed += direction * SPEED_STEP;
		this->speed = this->speed < SPEED_MIN ? SPEED_MIN : (this->speed > SPEED_MAX ? SPEED_MAX : this->speed);
	}
}

void MoodLight::loop() {
	this->updateBrightnessFade();
	this->updateRamps();

	if (this->brightness <= 0.0f) {
		for (uint32_t i = 0; i < kernal.resolution; i++) {
			kernal.pixels[i].r = 0;
			kernal.pixels[i].g = 0;
			kernal.pixels[i].b = 0;
		}
		return;
	}

	float deltaSeconds = application.delta * 0.000001f;

	if (this->fading) {
		this->fadeProgress += deltaSeconds / THEME_FADE_DURATION;
		if (this->fadeProgress >= 1.0f) {
			this->fading = false;
			this->fadeProgress = 1.0f;
		}
		PlasmaTheme *fromTheme = this->themeFor(this->fadeFromMode);
		if (fromTheme != nullptr)
			fromTheme->update(deltaSeconds, this->speed);
	}

	PlasmaTheme *activeTheme = this->themeFor(this->mode);
	if (activeTheme != nullptr)
		activeTheme->update(deltaSeconds, this->speed);

	float mix = this->fading ? smoothstep(this->fadeProgress) : 1.0f;

	for (uint32_t i = 0; i < kernal.resolution; i++) {
		float pos = (float)i / kernal.resolution;
		float r, g, b;
		this->modeColor(this->mode, pos, r, g, b);

		if (this->fading) {
			float fr, fg, fb;
			this->modeColor(this->fadeFromMode, pos, fr, fg, fb);
			r = fr + (r - fr) * mix;
			g = fg + (g - fg) * mix;
			b = fb + (b - fb) * mix;
		}

		r *= this->brightness;
		g *= this->brightness;
		b *= this->brightness;

		kernal.pixels[i].r = (uint8_t)roundf(r);
		kernal.pixels[i].g = (uint8_t)roundf(g);
		kernal.pixels[i].b = (uint8_t)roundf(b);
	}
}

void MoodLight::command(Command command) {
	switch (command) {
		case Command::FIRE_PRESS:
		case Command::A_PRESS:
		case Command::B_PRESS:
		case Command::C_PRESS:
		case Command::D_PRESS:
			this->levelPressed();
			break;

		case Command::FIRE2_PRESS:
			this->switchMode();
			break;

		case Command::DOWN_PRESS:
			this->brightnessRampDirection = -1;
			break;

		case Command::UP_PRESS:
			this->brightnessRampDirection = 1;
			break;

		case Command::DOWN_RELEASE:
			if (this->brightnessRampDirection == -1)
				this->brightnessRampDirection = 0;
			break;

		case Command::UP_RELEASE:
			if (this->brightnessRampDirection == 1)
				this->brightnessRampDirection = 0;
			break;

		case Command::LEFT_PRESS:
			this->modeRampDirection = -1;
			break;

		case Command::RIGHT_PRESS:
			this->modeRampDirection = 1;
			break;

		case Command::LEFT_RELEASE:
			if (this->modeRampDirection == -1)
				this->modeRampDirection = 0;
			break;

		case Command::RIGHT_RELEASE:
			if (this->modeRampDirection == 1)
				this->modeRampDirection = 0;
			break;

		case Command::ENCODER_LEFT:
			this->levelStep(-1);
			break;

		case Command::ENCODER_RIGHT:
			this->levelStep(1);
			break;

		case Command::ENCODER2_LEFT:
			this->modeStep(-1);
			break;

		case Command::ENCODER2_RIGHT:
			this->modeStep(1);
			break;

		default:
			break;
	}
}

static MoodLight *game = nullptr;

void game_init() {
	game = new MoodLight();
}

void game_destroy() {
	delete game;
	game = nullptr;
}

void game_loop() {
	game->loop();
}

void game_command(uint8_t command) {
	game->command((Command)command);
}
