#pragma once

#include "Clock.h"
#include "RTC.h"

class Application {
public:
	Clock clock;
	RTC rtc;

	inline void update() {
		clock.update();
		rtc.update();
	}
};
