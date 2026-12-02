#include "Note.h"
#include <math.h>

float Note::frequency(int note) {
	return 440 * pow(2, (note - Note::A4) / 12.0);
}

int Note::value(int note, int octave) {
	return octave * 12 + note + 1;
}
