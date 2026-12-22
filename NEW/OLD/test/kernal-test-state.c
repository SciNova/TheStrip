#include "../src/core/kernal.h"
#include "../src/core/application.h"
#include "../src/core/command.h"

#include <assert.h>
#include <stdint.h>

uint32_t fake_time;

uint32_t GETTIME() {
	return fake_time;
}

int main() {
	// kernal_init sets state to APP
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	assert(kernal.state == SYSTEM_STATE_APP);
	// kernal_init zeroes application
	application = (struct Application){100, 50, 25};
	kernal_init(0);
	assert(application.time == 0 && application.delta == 0 && application.delay_time == 0);
	// in APP mode, kernal_loop advances application's time and delta
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	fake_time = 30;
	kernal_loop();
	assert(application.time == 30);
	assert(application.delta == 30);
	// in OFF mode, kernal_loop advances application
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal.state = SYSTEM_STATE_OFF;
	fake_time = 50;
	kernal_loop();
	assert(application.time == 0 && application.delta == 0);
	// delay_time counts down normally while the elapsed delta is smaller than it
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	application.delay_time = 100;
	fake_time = 30;
	kernal_loop();
	assert(application.delay_time == 70);
	// delay_time clamps to exactly 0, rather than wrapping, when the elapsed delta is larger than it
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	application.delay_time = 10;
	fake_time = 50;
	kernal_loop();
	assert(application.delay_time == 0);
	// delay_time already at 0 stays at 0
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	application.delay_time = 0;
	fake_time = 30;
	kernal_loop();
	assert(application.delay_time == 0);
	// kernal_init resets paused to false
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal.paused = true;
	kernal_init(0);
	assert(kernal.paused == false);
	// while paused in APP mode, kernal_loop skips the whole application block: no time/delta/delay_time advance, no app_loop
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal.paused = true;
	application.delay_time = 100;
	fake_time = 30;
	kernal_loop();
	assert(application.time == 0 && application.delta == 0);
	assert(application.delay_time == 100);
	// delta is overwritten each loop, not accumulated
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	fake_time = 30;
	kernal_loop();
	assert(application.delta == 30);
	fake_time = 50;
	kernal_loop();
	assert(application.delta == 20);
	assert(application.time == 50);
	// POWER_SHORT_PRESS toggles OFF to APP
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal.state = SYSTEM_STATE_OFF;
	kernal_command(COMMAND_POWER_SHORT_PRESS);
	assert(kernal.state == SYSTEM_STATE_APP);
	// POWER_SHORT_PRESS toggles APP back to OFF
	kernal_command(COMMAND_POWER_SHORT_PRESS);
	assert(kernal.state == SYSTEM_STATE_OFF);
	// POWER_LONG_PRESS restarts the kernal, even while OFF
	kernal = (struct Kernal){0};
	fake_time = 12345;
	kernal_init(0);
	kernal.state = SYSTEM_STATE_OFF;
	kernal.paused = true;
	kernal.uptime.seconds = 77;
	kernal.uptime.microseconds = 55;
	application.time = 999;
	fake_time = 99999;
	kernal_command(COMMAND_POWER_LONG_PRESS);
	assert(kernal.tck_ == 99999);
	assert(kernal.state == SYSTEM_STATE_APP);
	assert(kernal.paused == false);
	assert(kernal.uptime.seconds == 0);
	assert(kernal.uptime.microseconds == 0);
	assert(application.time == 0);
	// PAUSE_PRESS toggles paused while in APP mode
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal_command(COMMAND_PLAY_PAUSE_PRESS);
	assert(kernal.paused == true);
	kernal_command(COMMAND_PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// PAUSE_PRESS does nothing in OFF mode
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal.state = SYSTEM_STATE_OFF;
	kernal_command(COMMAND_PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// PAUSE_PRESS does nothing in MENU mode
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal.state = SYSTEM_STATE_MENU;
	kernal_command(COMMAND_PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// MENU_LONG_PRESS restarts just the application while in APP mode
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	application.time = 999;
	application.delay_time = 50;
	kernal_command(COMMAND_MENU_LONG_PRESS);
	assert(application.time == 0 && application.delay_time == 0);
	assert(kernal.state == SYSTEM_STATE_APP);
	// MENU_LONG_PRESS does nothing outside APP mode
	kernal = (struct Kernal){0};
	fake_time = 0;
	kernal_init(0);
	kernal.state = SYSTEM_STATE_OFF;
	application.time = 999;
	kernal_command(COMMAND_MENU_LONG_PRESS);
	assert(application.time == 999);
	return 0;
}
