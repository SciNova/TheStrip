#ifndef APP_H
#define APP_H

#include <stdint.h>

#include "command.hpp"
#include "config.h"

class App {
public:
	uint32_t time;
	uint32_t delta;
	uint32_t *pixels;
	uint32_t resolution;

	App();
	virtual ~App() = default;

	virtual void loop() = 0;
	virtual void command(Command command) = 0;

	void clear();

	void seed(float x);
	float rnd();

	float floor(float x);
	float ceil(float x);
	float trunc(float x);
	float mod(float x, float y);
	float hypot(float x, float y);

	float sin(float x);
	float cos(float x);
	float tan(float x);
	float asin(float x);
	float acos(float x);
	float atan(float x);
	float atan2(float y, float x);
	float sinh(float x);
	float cosh(float x);
	float tanh(float x);

	float exp(float x);
	float log(float x);
	float log10(float x);
	float pow(float x, float y);
	float sqrt(float x);
	float cbrt(float x);
};

#endif
