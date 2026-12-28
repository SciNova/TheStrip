#ifndef ROTATING_SPRITE_H
#define ROTATING_SPRITE_H

#include "Sprite.h"

// A sprite that is the visible side of something turning. Both are in turns
// (0 to 1); what the strip shows depends on rotation - viewAngle.
class RotatingSprite : public Sprite {
public:
	static constexpr float PI = 3.14159265358979323846f;

	RotatingSprite(Program &program, uint32_t size) {
		this->program = &program;
		this->size = size;
		pixels = new uint32_t[this->size];
		clear();
	}

	float rotation = 0.0f;
	float viewAngle = 0.0f;

protected:
	RotatingSprite() {
	}

	// rotation - viewAngle, in [0, 1)
	float angle() {
		float a = program->mod(rotation - viewAngle, 1.0f);
		return a < 0 ? a + 1.0f : a;
	}
};

#endif
