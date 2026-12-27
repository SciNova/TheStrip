#ifndef MOJO_H
#define MOJO_H

#include <stdint.h>

struct Mojo {
	uint8_t code;
	uint16_t value;

	static constexpr uint8_t NONE = 0;
	static constexpr uint8_t ARPEGGIO = 1;
	static constexpr uint8_t BEND = 2;
	static constexpr uint8_t GLIDE = 3;
	static constexpr uint8_t VIBRATO = 4;
	static constexpr uint8_t DETUNE = 5;
	static constexpr uint8_t VOLUME = 6;
	static constexpr uint8_t FADE = 7;
	static constexpr uint8_t TREMOLO = 8;
	static constexpr uint8_t STUTTER = 9;
	static constexpr uint8_t GATE = 10;
	static constexpr uint8_t OFFSET = 11;
	static constexpr uint8_t PACE = 12;
	static constexpr uint8_t MASTER = 13;
	static constexpr uint8_t FILTER = 14;
	static constexpr uint8_t PAN = 15;
};

#endif
