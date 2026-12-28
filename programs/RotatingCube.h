#ifndef ROTATING_CUBE_H
#define ROTATING_CUBE_H

#include "RotatingSprite.h"

// A cube turning around its axis, of which the strip sees one or two faces.
// faces is faceCount rows of faceSize pixels, TRANSPARENT where a face is empty.
class RotatingCube : public RotatingSprite {
public:
	RotatingCube(Program &program, const uint32_t *faces, uint32_t faceSize, uint32_t faceCount, bool invert = false) {
		this->program = &program;
		this->size = sizeFor(program, faceSize);
		pixels = new uint32_t[this->size];
		clear();
		this->faces = faces;
		this->faceSize = faceSize;
		this->faceCount = faceCount;
		this->invert = invert;
	}

	void update() {
		clear();

		float a = angle();
		if (invert)
			a = program->mod(a + 0.5f, 1.0f);

		float quarter = program->mod(a * faceCount, 1.0f);
		float turn = quarter * PI / 2.0f;
		float cosA = program->cos(turn);
		float sinA = program->sin(turn);

		int length1 = (int)program->floor(cosA * faceSize);
		int length2 = (int)program->floor(sinA * faceSize);
		int start = (int)program->floor(((int)size - (length1 + length2)) / 2.0f);

		uint32_t face = (uint32_t)program->floor(a * faceCount) % faceCount;
		const uint32_t *face1 = faces + face * faceSize;
		const uint32_t *face2 = faces + ((face + 1) % faceCount) * faceSize;

		float maxY = faceSize * program->sqrt(2.0f) / 2.0f;

		for (int p = 0; p < length1; p++) {
			float y = ((float)p / length1 - 0.5f) * faceSize * sinA;
			float brightness = clamp((y + maxY) / (2.0f * maxY));
			uint32_t color = face1[facePixel(p, length1)];
			if (color != TRANSPARENT)
				pixels[start + p] = dim(color, brightness);
		}

		for (int p = 0; p < length2; p++) {
			float y = ((float)p / length2 - 0.5f) * faceSize * cosA;
			float brightness = clamp(1.0f - (y + maxY) / (2.0f * maxY));
			uint32_t color = face2[facePixel(p, length2)];
			if (color != TRANSPARENT)
				pixels[start + length1 + p] = dim(color, brightness);
		}

		Sprite::update();
	}

private:
	const uint32_t *faces = nullptr;
	uint32_t faceSize = 0;
	uint32_t faceCount = 0;
	bool invert = false;

	// wide enough for two faces seen at 45 degrees, and odd so it has a middle pixel
	static uint32_t sizeFor(Program &program, uint32_t faceSize) {
		uint32_t size = (uint32_t)program.ceil(faceSize * program.sqrt(2.0f));
		return size % 2 == 0 ? size + 1 : size;
	}

	uint32_t facePixel(int p, int length) {
		int i = (int)program->floor((float)p / length * faceSize);
		return i < 0 ? 0 : (uint32_t)i >= faceSize ? faceSize - 1 : (uint32_t)i;
	}

	static float clamp(float x) {
		return x < 0 ? 0 : x > 1 ? 1 : x;
	}
};

#endif
