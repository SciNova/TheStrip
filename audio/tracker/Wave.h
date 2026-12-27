#ifndef WAVE_H
#define WAVE_H

#include <stdint.h>

struct Wave {
	uint8_t form;
	float spin;
	struct {
		uint32_t length;
		const int16_t *data;
	} custom;

	static constexpr uint8_t NONE = 0;
	static constexpr uint8_t SINUS = 1;
	static constexpr uint8_t SQUARE = 2;
	static constexpr uint8_t SAWTOOTH = 3;
	static constexpr uint8_t NOISE = 4;
	static constexpr uint8_t WASTOOTH = 5;
	static constexpr uint8_t NISUS = 6;
	static constexpr uint8_t SUAQER = 7;
	static constexpr uint8_t CUSTOM = 8;
	static constexpr uint8_t MUSTOC = 9;
};

#endif
