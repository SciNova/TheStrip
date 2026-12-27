#include "Strip.h"

Strip::Strip(uint8_t length) {
	this->length = length;
	pixels = new uint32_t[length];
	for (int i = 0; i < length; i++) {
		pixels[i] = 0;
	}
}

void Strip::clear() {
	for (int i = 0; i < length; i++) {
		pixels[i] = 0;
	}
}
