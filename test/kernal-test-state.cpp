#include <assert.h>
#include <stdint.h>

// the tests look at the private state too
#define private public
#include "../kernal/kernal.h"
#undef private

uint32_t fake_time;

uint32_t GETTIME() {
	return fake_time;
}

void RENDER() {
}

float RANDOM() {
	return 0;
}

void SEED(uint32_t value) {
}

Program test_program;

int main() {
	program = &test_program;
	// kernal.init sets state to APP
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	assert(kernal.state == Kernal::State::PROGRAM);
	// kernal.init zeroes the program
	test_program.time = 100;
	test_program.delta = 50;
	test_program.delayTime = 25;
	kernal.init();
	assert(program->time == 0 && program->delta == 0 && program->delayTime == 0);
	// in APP mode, kernal.loop advances the program's time and delta, one audio sample at a time
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = 30;
	kernal.loop();
	assert(program->time == 23);
	assert(program->delta == 23);
	// in OFF mode, kernal.loop advances the program
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.state = Kernal::State::OFF;
	fake_time = 50;
	kernal.loop();
	assert(program->time == 0 && program->delta == 0);
	// delayTime counts down normally while the elapsed delta is smaller than it
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	program->delayTime = 100;
	fake_time = 30;
	kernal.loop();
	assert(program->delayTime == 77);
	// delayTime clamps to exactly 0, rather than wrapping, when the elapsed delta is larger than it
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	program->delayTime = 10;
	fake_time = 50;
	kernal.loop();
	assert(program->delayTime == 0);
	// delayTime already at 0 stays at 0
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	program->delayTime = 0;
	fake_time = 30;
	kernal.loop();
	assert(program->delayTime == 0);
	// kernal.init resets paused to false
	kernal = Kernal();
	fake_time = 0;
	kernal.paused = true;
	kernal.init();
	assert(kernal.paused == false);
	// while paused in APP mode, kernal.loop skips the whole program block: no time/delta/delayTime advance, no program loop
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.paused = true;
	program->delayTime = 100;
	fake_time = 30;
	kernal.loop();
	assert(program->time == 0 && program->delta == 0);
	assert(program->delayTime == 100);
	// delta is overwritten each loop, not accumulated
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	fake_time = 30;
	kernal.loop();
	assert(program->delta == 23);
	fake_time = 50;
	kernal.loop();
	assert(program->delta == 22);
	assert(program->time == 45);
	// POWER_SHORT_PRESS toggles OFF to APP
	kernal = Kernal();
	fake_time = 0;
	kernal.state = Kernal::State::OFF;
	kernal.command(0, Command::POWER_SHORT_PRESS);
	assert(kernal.state == Kernal::State::PROGRAM);
	// POWER_SHORT_PRESS toggles APP back to OFF
	kernal.command(0, Command::POWER_SHORT_PRESS);
	assert(kernal.state == Kernal::State::OFF);
	// POWER_LONG_PRESS restarts the kernal, even while OFF
	kernal = Kernal();
	fake_time = 12345;
	kernal.init();
	kernal.state = Kernal::State::OFF;
	kernal.paused = true;
	kernal.uptime.seconds = 77;
	kernal.uptime.microseconds = 55;
	program->time = 999;
	fake_time = 99999;
	kernal.command(0, Command::POWER_LONG_PRESS);
	assert(kernal.tck == 99999);
	assert(kernal.state == Kernal::State::PROGRAM);
	assert(kernal.paused == false);
	assert(kernal.uptime.seconds == 0);
	assert(kernal.uptime.microseconds == 0);
	assert(program->time == 0);
	// PAUSE_PRESS toggles paused while in APP mode
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.command(0, Command::PLAY_PAUSE_PRESS);
	assert(kernal.paused == true);
	kernal.command(0, Command::PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// PAUSE_PRESS does nothing in OFF mode
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.state = Kernal::State::OFF;
	kernal.command(0, Command::PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// PAUSE_PRESS does nothing in MENU mode
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.state = Kernal::State::LAUNCHER;
	kernal.command(0, Command::PLAY_PAUSE_PRESS);
	assert(kernal.paused == false);
	// MENU_LONG_PRESS restarts just the program while in APP mode
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	program->time = 999;
	program->delayTime = 50;
	kernal.command(0, Command::MENU_LONG_PRESS);
	assert(program->time == 0 && program->delayTime == 0);
	assert(kernal.state == Kernal::State::PROGRAM);
	// MENU_LONG_PRESS does nothing outside APP mode
	kernal = Kernal();
	fake_time = 0;
	kernal.init();
	kernal.state = Kernal::State::OFF;
	program->time = 999;
	kernal.command(0, Command::MENU_LONG_PRESS);
	assert(program->time == 999);
	return 0;
}
