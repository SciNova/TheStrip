#include "MoodLight.h"

#include <math.h>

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

MoodLight::PlasmaTheme::PlasmaTheme() {
	scale = 0.0f;
	colors = nullptr;
	colorCount = 0;
}

MoodLight::PlasmaTheme::PlasmaTheme(float s, const float c[][3], int count) {
	scale = s;
	colors = c;
	colorCount = count;
}

float MoodLight::PlasmaTheme::value(float pos) {
	const float twoPi = (float)M_PI * 2.0f;
	float x = pos * scale * twoPi;
	float t = phase;
	float warp = WARP * sinf(t * 0.31f + x * 0.5f);
	float v = 0.0f;
	v += sinf(x + warp + t);
	v += sinf(x * 1.7f - t * 0.8f + 2.1f);
	v += sinf(x * 0.46f + t * 1.6f + 4.0f);
	v += sinf((x + warp) * 2.3f - t * 1.1f);
	return v * 0.25f;
}

void MoodLight::PlasmaTheme::gradient(float t, float &r, float &g, float &b) {
	float clamped = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
	int segments = colorCount - 1;
	float scaled = clamped * segments;
	int idx = (int)scaled;
	if (idx > segments - 1)
		idx = segments - 1;
	float frac = scaled - idx;
	const float *a = colors[idx];
	const float *c = colors[idx + 1];
	r = a[0] + (c[0] - a[0]) * frac;
	g = a[1] + (c[1] - a[1]) * frac;
	b = a[2] + (c[2] - a[2]) * frac;
}

void MoodLight::PlasmaTheme::update(MoodLight &game) {
	phase += game.speed * PlasmaTheme::SPEED * game.delta / 1000000;
}

void MoodLight::PlasmaTheme::colorAt(float pos, float &r, float &g, float &b) {
	float v = value(pos);
	gradient((v + 1.0f) * 0.5f, r, g, b);
}

MoodLight::MoodLight() {
	oceanTheme = PlasmaTheme(1.2f, OCEAN_COLORS, 4);
	natureTheme = PlasmaTheme(2.4f, NATURE_COLORS, 4);
	fireTheme = PlasmaTheme(5.5f, FIRE_COLORS, 4);
}

MoodLight::PlasmaTheme *MoodLight::themeFor(Mode m) {
	switch (m) {
		case Mode::OCEAN: return &oceanTheme;
		case Mode::NATURE: return &natureTheme;
		case Mode::FIRE: return &fireTheme;
		default: return nullptr;
	}
}

void MoodLight::modeColor(Mode m, float pos, float &r, float &g, float &b) {
	if (m == Mode::WHITE) {
		float coolR = 0.8f, coolG = 0.8f, coolB = 1.0f;
		float warmR = 1.0f, warmG = 0.6f, warmB = 0.2f;
		float t = temperature;
		r = (coolR + t * (warmR - coolR)) * 255.0f;
		g = (coolG + t * (warmG - coolG)) * 255.0f;
		b = (coolB + t * (warmB - coolB)) * 255.0f;
		return;
	}
	if (m == Mode::COLOR) {
		uint32_t color = hsvToRgb(hue, 1.0f, 1.0f);
		r = (color >> 16) & 0xFF;
		g = (color >> 8) & 0xFF;
		b = color & 0xFF;
		return;
	}
	themeFor(m)->colorAt(pos, r, g, b);
}

void MoodLight::switchMode() {
	fadeFromMode = mode;
	if (mode == Mode::FIRE) {
		mode = Mode::WHITE;
	} else {
		mode = (Mode)((int)mode + 1);
	}
	fadeProgress = 0.0f;
	fading = true;
}

void MoodLight::levelPressed() {
	if (brightnessFade) {
		brightnessFadeStart = brightness;
		brightnessFadeTarget = brightnessFadeTarget == 1.0f ? 0.0f : 1.0f;
		brightnessFadeStartTime = time;
	} else {
		brightnessFade = true;
		brightnessFadeStartTime = time;
		brightnessFadeStart = brightness;
		brightnessFadeTarget = brightness < 1.0f ? 1.0f : 0.0f;
	}
}

void MoodLight::updateBrightnessFade() {
	if (!brightnessFade)
		return;
	uint32_t elapsed = time - brightnessFadeStartTime;
	if (elapsed >= FADE_DURATION) {
		brightness = brightnessFadeTarget;
		brightnessFade = false;
	} else {
		float t = (float)elapsed / FADE_DURATION;
		brightness = brightnessFadeStart + (brightnessFadeTarget - brightnessFadeStart) * t;
	}
}

void MoodLight::updateRamps() {
	if (brightnessRampDirection != 0) {
		brightnessFade = false;
		brightness += brightnessRampDirection * RAMP_SPEED * delta / 1000000;
		brightness = brightness < 0.0f ? 0.0f : (brightness > 1.0f ? 1.0f : brightness);
	}

	if (modeRampDirection != 0) {
		if (mode == Mode::WHITE) {
			temperature += modeRampDirection * RAMP_SPEED * delta / 1000000;
			temperature = temperature < 0.0f ? 0.0f : (temperature > 1.0f ? 1.0f : temperature);
		} else if (mode == Mode::COLOR) {
			hue += modeRampDirection * RAMP_SPEED * delta / 1000000;
			hue = fmodf(fmodf(hue, 1.0f) + 1.0f, 1.0f);
		} else {
			speed += modeRampDirection * SPEED_RAMP_SPEED * delta / 1000000;
			speed = speed < SPEED_MIN ? SPEED_MIN : (speed > SPEED_MAX ? SPEED_MAX : speed);
		}
	}
}

void MoodLight::levelStep(int direction) {
	brightnessFade = false;
	brightness += direction / 100.0f;
	brightness = brightness < 0.0f ? 0.0f : (brightness > 1.0f ? 1.0f : brightness);
}

void MoodLight::modeStep(int direction) {
	if (mode == Mode::WHITE) {
		temperature += direction / 50.0f;
		temperature = temperature < 0.0f ? 0.0f : (temperature > 1.0f ? 1.0f : temperature);
	} else if (mode == Mode::COLOR) {
		hue += direction / 360.0f;
		hue = fmodf(fmodf(hue, 1.0f) + 1.0f, 1.0f);
	} else {
		speed += direction * SPEED_STEP;
		speed = speed < SPEED_MIN ? SPEED_MIN : (speed > SPEED_MAX ? SPEED_MAX : speed);
	}
}

void MoodLight::loop() {
	updateBrightnessFade();
	updateRamps();

	if (brightness <= 0.0f) {
		clear();
		return;
	}

	if (fading) {
		fadeProgress += delta / THEME_FADE_DURATION / 1000000;
		if (fadeProgress >= 1.0f) {
			fading = false;
			fadeProgress = 1.0f;
		}
		PlasmaTheme *fromTheme = themeFor(fadeFromMode);
		if (fromTheme != nullptr)
			fromTheme->update(*this);
	}

	PlasmaTheme *activeTheme = themeFor(mode);
	if (activeTheme != nullptr)
		activeTheme->update(*this);

	float mix = fading ? fadeProgress * fadeProgress * (3.0f - 2.0f * fadeProgress) : 1.0f;

	for (uint32_t i = 0; i < resolution; i++) {
		float pos = (float)i / resolution;
		float r, g, b;
		modeColor(mode, pos, r, g, b);

		if (fading) {
			float fr, fg, fb;
			modeColor(fadeFromMode, pos, fr, fg, fb);
			r = fr + (r - fr) * mix;
			g = fg + (g - fg) * mix;
			b = fb + (b - fb) * mix;
		}

		r *= brightness;
		g *= brightness;
		b *= brightness;

		pixels[i] = ((uint32_t)roundf(r) << 16) | ((uint32_t)roundf(g) << 8) | (uint32_t)roundf(b);
	}
}

void MoodLight::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::FIRE_PRESS:
		case Command::A_PRESS:
		case Command::B_PRESS:
		case Command::C_PRESS:
		case Command::D_PRESS:
			levelPressed();
			break;

		case Command::FIRE2_PRESS:
			switchMode();
			break;

		case Command::DOWN_PRESS:
			brightnessRampDirection = -1;
			break;

		case Command::UP_PRESS:
			brightnessRampDirection = 1;
			break;

		case Command::DOWN_RELEASE:
			if (brightnessRampDirection == -1)
				brightnessRampDirection = 0;
			break;

		case Command::UP_RELEASE:
			if (brightnessRampDirection == 1)
				brightnessRampDirection = 0;
			break;

		case Command::LEFT_PRESS:
			modeRampDirection = -1;
			break;

		case Command::RIGHT_PRESS:
			modeRampDirection = 1;
			break;

		case Command::LEFT_RELEASE:
			if (modeRampDirection == -1)
				modeRampDirection = 0;
			break;

		case Command::RIGHT_RELEASE:
			if (modeRampDirection == 1)
				modeRampDirection = 0;
			break;

		case Command::ENCODER_LEFT:
			levelStep(-1);
			break;

		case Command::ENCODER_RIGHT:
			levelStep(1);
			break;

		case Command::ENCODER2_LEFT:
			modeStep(-1);
			break;

		case Command::ENCODER2_RIGHT:
			modeStep(1);
			break;

		default:
			break;
	}
}
