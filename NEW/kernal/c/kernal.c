#include "kernal.h"

#include "command.h"
#include "input.h"
#include "program.h"

#include <math.h>

struct Kernal kernal;
struct Program *program;

void kernal_init() {
	kernal.tck_ = GETTIME();
	kernal.time = kernal.tck_;
	kernal.refresh_ = kernal.tck_;
	kernal.resolution = RESOLUTION;
	kernal.uptime.seconds = 0;
	kernal.uptime.microseconds = 0;
	if (program) {
		if (program->destroy)
			program->destroy();
		program->time = 0;
		program->delta = 0;
		program->delay_time = 0;
		if (program->create)
			program->create();
	}
#ifdef HAS_WIRED_PADS
	pad_init(&host_pad);
	pad_init(&guest_pad);
#endif
	kernal.state = KERNAL_STATE_PROGRAM;
	kernal.paused = false;
}

void kernal_loop() {
#ifdef HAS_WIRED_PADS
	READ_BUTTONS();
#endif
	uint32_t now = GETTIME();
	uint32_t delta = now - kernal.tck_;
	kernal.tck_ = now;
	if (kernal.state != KERNAL_STATE_OFF) {
		kernal.uptime.microseconds += delta;
		if (kernal.uptime.microseconds >= 1000000) {
			kernal.uptime.microseconds -= 1000000;
			kernal.uptime.seconds++;
		}
	}
	if (kernal.tck_ - kernal.refresh_ >= FPS_INTERVAL) {
		kernal.refresh_ = kernal.tck_;
		RENDER();
	}
	if (kernal.state == KERNAL_STATE_PROGRAM && !kernal.paused && program) {
		program->delta = delta;
		program->time += delta;
		if (program->delay_time > 0) {
			if (delta >= program->delay_time) {
				program->delay_time = 0;
			} else {
				program->delay_time -= delta;
			}
		}
		if (program->loop)
			program->loop();
	}
	for (;;) {
		float microseconds = kernal.time % 1000000;
		float samplerate_step = floorf(microseconds / SAMPLERATE_INTERVAL);
		while (roundf(samplerate_step * SAMPLERATE_INTERVAL) <= microseconds)
			samplerate_step++;
		uint32_t samplerate_time = roundf(samplerate_step * SAMPLERATE_INTERVAL);
		uint32_t gap = samplerate_time - microseconds;
		if (gap > kernal.tck_ - kernal.time)
			return;
		kernal.delta = gap;
		kernal.time += gap;
		// audio_render()
	}
}

void kernal_command(uint8_t command) {
	switch (command) {
		case COMMAND_POWER_SHORT_PRESS:
			if (kernal.state == KERNAL_STATE_OFF) {
				kernal.state = KERNAL_STATE_PROGRAM;
			} else if (kernal.state == KERNAL_STATE_PROGRAM) {
				kernal.state = KERNAL_STATE_OFF;
			}
			break;
		case COMMAND_POWER_LONG_PRESS:
			kernal_init();
			break;
		case COMMAND_PLAY_PAUSE_PRESS:
			if (kernal.state == KERNAL_STATE_PROGRAM) {
				kernal.paused = !kernal.paused;
			}
			break;
		case COMMAND_MENU_LONG_PRESS:
			if (kernal.state == KERNAL_STATE_PROGRAM && program) {
				if (program->destroy)
					program->destroy();
				program->time = 0;
				program->delay_time = 0;
				if (program->create)
					program->create();
			}
			break;
		case COMMAND_A_PRESS: case COMMAND_A_RELEASE:
		case COMMAND_B_PRESS: case COMMAND_B_RELEASE:
		case COMMAND_C_PRESS: case COMMAND_C_RELEASE:
		case COMMAND_D_PRESS: case COMMAND_D_RELEASE:
		case COMMAND_X_PRESS: case COMMAND_X_RELEASE:
		case COMMAND_Y_PRESS: case COMMAND_Y_RELEASE:
		case COMMAND_Z_PRESS: case COMMAND_Z_RELEASE:
		case COMMAND_W_PRESS: case COMMAND_W_RELEASE:
		case COMMAND_FIRE_PRESS: case COMMAND_FIRE_RELEASE:
		case COMMAND_FIRE2_PRESS: case COMMAND_FIRE2_RELEASE:
		case COMMAND_UP_PRESS: case COMMAND_UP_RELEASE:
		case COMMAND_DOWN_PRESS: case COMMAND_DOWN_RELEASE:
		case COMMAND_LEFT_PRESS: case COMMAND_LEFT_RELEASE:
		case COMMAND_RIGHT_PRESS: case COMMAND_RIGHT_RELEASE:
		case COMMAND_PREV_SHORT_PRESS: case COMMAND_PREV_LONG_PRESS:
		case COMMAND_NEXT_SHORT_PRESS: case COMMAND_NEXT_LONG_PRESS:
			if (kernal.state == KERNAL_STATE_PROGRAM && program && program->command) {
				program->command(command);
			}
			break;
	}
}
