#ifndef KERNAL_H
#define KERNAL_H

#include <stdint.h>

#include "../programs/Command.h"
#include "../programs/Program.h"
#include "config.h"

extern "C" {
extern uint32_t GETTIME();
extern float RANDOM();
extern void SEED(uint32_t value);
extern float MIN(float x, float y);
extern float MAX(float x, float y);
extern float ABS(float x);
extern float ROUND(float x);
extern void RENDER();
#ifdef HAS_WIRED_PADS
extern void READ_BUTTONS();
#endif
}

struct Uptime {
	uint32_t seconds = 0;
	uint32_t microseconds = 0;
};

class Kernal {
private:
	uint32_t tck = 0;
	uint32_t refresh = 0;

public:
	enum class State {
		OFF,
		LAUNCHER,
		PROGRAM,
	};

	static constexpr float SAMPLERATE_INTERVAL = 1000000.0f / SAMPLERATE;
	static constexpr float FPS_INTERVAL = 1000000.0f / FPS;

	uint32_t time = 0;
	uint32_t delta = 0;
	Uptime uptime{};
	State state = State::OFF;
	bool paused = false;
	uint32_t pixels[RESOLUTION] = {};
	uint32_t resolution = RESOLUTION;

	void init();
	void loop();
	void command(Command command);
};

extern Kernal kernal;

extern Program *program;

#endif
