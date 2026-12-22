#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include <stdint.h>

class Application {
public:
	uint32_t time;
	uint32_t delta;
	uint32_t delayTime;
	float phase = 0.0f;

	void init();
	void loop();
};

extern Application application;

#endif
