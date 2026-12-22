#ifndef MOODLIGHT_H
#define MOODLIGHT_H

#include <stdint.h>

#include "App.h"
#include "command.hpp"

class PlasmaTheme {
private:
	static constexpr float SPEED = 1.8f;
	static constexpr float WARP = 0.35f;

	float scale;
	const float (*colors)[3];
	int colorCount;
	float phase = 0.0f;

	float value(float pos);
	void gradient(float t, float &r, float &g, float &b);

public:
	PlasmaTheme();
	PlasmaTheme(float scale, const float colors[][3], int colorCount);

	void update(float deltaSeconds, float gameSpeed);
	void colorAt(float pos, float &r, float &g, float &b);
};

enum class MoodLightMode {
	WHITE,
	COLOR,
	OCEAN,
	NATURE,
	FIRE,
};

class MoodLight : public App {
private:
	PlasmaTheme oceanTheme;
	PlasmaTheme natureTheme;
	PlasmaTheme fireTheme;

	MoodLightMode mode = MoodLightMode::WHITE;
	float brightness = 0.5f;
	float temperature = 0.5f;
	float hue = 0.0f;
	float speed = 1.0f;

	bool fading = false;
	MoodLightMode fadeFromMode = MoodLightMode::WHITE;
	float fadeProgress = 0.0f;

	bool brightnessFade = false;
	uint32_t brightnessFadeStartTime = 0;
	float brightnessFadeStart = 0.0f;
	float brightnessFadeTarget = 0.0f;

	int brightnessRampDirection = 0;
	int modeRampDirection = 0;

	PlasmaTheme *themeFor(MoodLightMode m);
	void modeColor(MoodLightMode m, float pos, float &r, float &g, float &b);
	void switchMode();
	void levelPressed();
	void updateBrightnessFade();
	void updateRamps();
	void levelStep(int direction);
	void modeStep(int direction);

public:
	MoodLight();

	void loop() override;
	void command(Command command) override;
};

#endif
