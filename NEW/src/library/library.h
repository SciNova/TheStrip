#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	uint32_t size;
	const int16_t *data;
} AudioClip;

struct Library {
	AudioClip sounds[2];
};

extern struct Library library;

#ifdef __cplusplus
}
#endif

#endif
