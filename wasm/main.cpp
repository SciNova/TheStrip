#include "Application.h"
#include <cstdio>

Application app;

void setup() {
}

void loop() {
	app.update();
#if !defined(__EMSCRIPTEN__)
	printf("clock.time = %f  |  rtc.date = %ld  rtc.time = %f\n",
		app.clock.time, app.rtc.date, app.rtc.time);
	fflush(stdout);
#endif
}

#if defined(__EMSCRIPTEN__)

#include <emscripten.h>
#include <emscripten/bind.h>

EMSCRIPTEN_BINDINGS(application_module) {
	emscripten::class_<Clock>("Clock")
		.property("time", &Clock::time)
		.property("delta", &Clock::delta);

	emscripten::class_<RTC>("RTC")
		.property("date", &RTC::date)
		.property("time", &RTC::time);

	emscripten::class_<Application>("Application")
		.property("clock", &Application::clock)
		.property("rtc", &Application::rtc);

	emscripten::function("getApplication", emscripten::optional_override([]() -> Application* {
		return &app;
	}), emscripten::allow_raw_pointers());
}

int main() {
	setup();
	emscripten_set_main_loop(loop, 0, 1);
	return 0;
}

#else

int main() {
	setup();
	for (int i = 0; i < 5; i++) {
		loop();
	}
	return 0;
}

#endif
