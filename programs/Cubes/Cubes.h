#ifndef CUBES_H
#define CUBES_H

#include <stdint.h>

#include "Program.h"
#include "Command.h"
#include "RotatingCube.h"

class Cubes : public Program {
private:
	static constexpr int MAX_CUBES = 5;
	static constexpr int FACE_COUNT = 6;
	static constexpr int FACE_SIZE = 15;
	// between two cubes, so that a thin gap is never mistaken for a dot
	static constexpr int MIN_GAP = 2;
	static constexpr float MIN_SPEED = 4.0f;
	static constexpr float MAX_SPEED = 10.0f;
	static constexpr float MIN_DURATION = 0.5f;
	static constexpr float MAX_DURATION = 2.0f;
	static constexpr float DECELERATION = 6.0f;

	static const uint32_t FACES[FACE_COUNT * FACE_SIZE];

	enum class Stage {
		IDLE,
		ROLLING,
	};

	// rotation is in turns, a whole number of sixths puts a face in front
	RotatingCube *cubes[MAX_CUBES];
	float speed[MAX_CUBES];
	float remaining[MAX_CUBES];
	int lastFace[MAX_CUBES];
	int maxCount = 0;
	int count = 0;
	Stage stage = Stage::IDLE;

	bool stopped(int i);

public:
	Cubes();
	~Cubes();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
