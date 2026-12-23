#ifndef HEADER_H
#define HEADER_H

#include <stdint.h>

struct Header {
	void (*create)(void);
	void (*loop)(void);
	void (*destroy)(void);
	void (*command)(uint8_t command);
};

#endif
