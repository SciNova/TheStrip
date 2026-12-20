#ifndef KERNAL_HPP
#define KERNAL_HPP

#include <stdint.h>

#include "command.hpp"
#include "common.hpp"

constexpr uint32_t RESOLUTION = 120;

class Pixel {
public:
	uint8_t dummy = 0;
	uint8_t r = 0;
	uint8_t g = 0;
	uint8_t b = 0;
};

struct Uptime {
	uint32_t seconds = 0;
	uint32_t microseconds = 0;
};

enum class SystemState {
	OFF,
	MENU,
	APP,
};

class Kernal {
private:
	uint32_t tck = 0;
	uint32_t refresh = 0;

public:
	static constexpr float SAMPLERATE_INTERVAL = 1000000.0f / SAMPLERATE;
	static constexpr float FPS_INTERVAL = 1000000.0f / FPS;

	uint32_t time = 0;
	uint32_t delta = 0;
	Uptime uptime{};
	SystemState state = SystemState::OFF;
	bool paused = false;
	Pixel pixels[RESOLUTION] = {};
	uint32_t resolution = RESOLUTION;
	uint32_t seed = 0;

	void init(uint32_t seed);
	void loop();
	void command(Command command);
	float rnd();
};

extern Kernal kernal;

#endif
