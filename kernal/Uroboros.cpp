#include "Uroboros.h"

void Uroboros::write(float sample) {
	samples[head] = (int16_t)(sample * 32767.0f);
	head = (head + 1) % UROBOROS_SIZE;
}
