#ifndef PART_H
#define PART_H

#include <stdint.h>

#include "Note.h"

struct Part {
	uint16_t length;
	const Note *notes;
};

#endif
