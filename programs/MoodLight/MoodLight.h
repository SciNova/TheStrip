#ifndef MOODLIGHT_H
#define MOODLIGHT_H

#include <stdint.h>

#include "Program.h"
#include "Command.h"

class MoodLight : public Program {
private:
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

		void update(MoodLight &game);
		void colorAt(float pos, float &r, float &g, float &b);
	};

	enum class Mode {
		WHITE,
		COLOR,
		OCEAN,
		NATURE,
		FIRE,
	};

	PlasmaTheme oceanTheme;
	PlasmaTheme natureTheme;
	PlasmaTheme fireTheme;

	Mode mode = Mode::WHITE;
	float brightness = 0.5f;
	float temperature = 0.5f;
	float hue = 0.0f;
	float speed = 1.0f;

	bool fading = false;
	Mode fadeFromMode = Mode::WHITE;
	float fadeProgress = 0.0f;

	bool brightnessFade = false;
	uint32_t brightnessFadeStartTime = 0;
	float brightnessFadeStart = 0.0f;
	float brightnessFadeTarget = 0.0f;

	int brightnessRampDirection = 0;
	int modeRampDirection = 0;

	PlasmaTheme *themeFor(Mode m);
	void modeColor(Mode m, float pos, float &r, float &g, float &b);
	void switchMode();
	void levelPressed();
	void updateBrightnessFade();
	void updateRamps();
	void levelStep(int direction);
	void modeStep(int direction);

public:
	MoodLight();

	void loop();
	void command(uint8_t pad, Command command);
};

#endif
