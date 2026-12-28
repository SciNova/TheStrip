#include "kernal.h"

#include <math.h>

#include "PhonMaster.h"
#include "input.h"

Kernal kernal;
Program *program;

void Kernal::init() {
	this->tck = GETTIME();
	this->time = this->tck;
	this->refresh = this->tck;
	this->uptime.seconds = 0;
	this->uptime.microseconds = 0;
	if (program) {
		if (program->destroy)
			program->destroy();
		program->time = 0;
		program->delta = 0;
		program->delayTime = 0;
		phonMaster.clear();
		if (program->create)
			program->create();
	}
#ifdef HAS_WIRED_PADS
	hostPad.init();
	guestPad.init();
#endif
	this->state = State::PROGRAM;
	this->paused = false;
}

void Kernal::loop() {
#ifdef HAS_WIRED_PADS
	READ_BUTTONS();
#endif
	uint32_t now = GETTIME();
	uint32_t delta = now - this->tck;
	this->tck = now;
	if (this->state != State::OFF) {
		this->uptime.microseconds += delta;
		if (this->uptime.microseconds >= 1000000) {
			this->uptime.microseconds -= 1000000;
			this->uptime.seconds++;
		}
	}
	if (this->tck - this->refresh >= FPS_INTERVAL) {
		this->refresh = this->tck;
		RENDER();
	}
	bool running = this->state == State::PROGRAM && !this->paused && program;
	uint32_t before = running ? program->time : 0;
	for (;;) {
		float microseconds = this->time % 1000000;
		float samplerate_step = floorf(microseconds / SAMPLERATE_INTERVAL);
		while (roundf(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds)
			samplerate_step++;
		uint32_t samplerate_time = roundf(samplerate_step * SAMPLERATE_INTERVAL);
		uint32_t gap = samplerate_time - microseconds;
		if (gap > this->tck - this->time)
			break;
		this->delta = gap;
		this->time += gap;
		if (running) {
			program->time += gap;
			phonMaster.render(program->time);
		} else {
			phonMaster.silence();
		}
	}
	if (running) {
		program->delta = program->time - before;
		if (program->delayTime > 0) {
			if (program->delta >= program->delayTime) {
				program->delayTime = 0;
			} else {
				program->delayTime -= program->delta;
			}
		}
		if (program->loop)
			program->loop();
	}
}

void Kernal::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::POWER_SHORT_PRESS:
			if (this->state == State::OFF) {
				this->state = State::PROGRAM;
			} else if (this->state == State::PROGRAM) {
				this->state = State::OFF;
			}
			break;
		case Command::POWER_LONG_PRESS:
			this->init();
			break;
		case Command::PLAY_PAUSE_PRESS:
			if (this->state == State::PROGRAM) {
				this->paused = !this->paused;
			}
			break;
		case Command::MENU_LONG_PRESS:
			if (this->state == State::PROGRAM && program) {
				if (program->destroy)
					program->destroy();
				program->time = 0;
				program->delayTime = 0;
				phonMaster.clear();
				if (program->create)
					program->create();
			}
			break;
		case Command::A_PRESS: case Command::A_RELEASE:
		case Command::B_PRESS: case Command::B_RELEASE:
		case Command::C_PRESS: case Command::C_RELEASE:
		case Command::D_PRESS: case Command::D_RELEASE:
		case Command::X_PRESS: case Command::X_RELEASE:
		case Command::Y_PRESS: case Command::Y_RELEASE:
		case Command::Z_PRESS: case Command::Z_RELEASE:
		case Command::W_PRESS: case Command::W_RELEASE:
		case Command::FIRE_PRESS: case Command::FIRE_RELEASE:
		case Command::FIRE2_PRESS: case Command::FIRE2_RELEASE:
		case Command::UP_PRESS: case Command::UP_RELEASE:
		case Command::DOWN_PRESS: case Command::DOWN_RELEASE:
		case Command::LEFT_PRESS: case Command::LEFT_RELEASE:
		case Command::RIGHT_PRESS: case Command::RIGHT_RELEASE:
		case Command::PREV_SHORT_PRESS: case Command::PREV_LONG_PRESS:
		case Command::NEXT_SHORT_PRESS: case Command::NEXT_LONG_PRESS:
			if (this->state == State::PROGRAM && program && program->command) {
				program->command(pad, (uint8_t)command);
			}
			break;
		default:
			break;
	}
}
