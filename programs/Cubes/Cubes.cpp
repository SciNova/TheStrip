#include "Cubes.h"

#include "Color.h"
#include "Sound.h"

#define W Color::WHITE
#define o Color::BLACK

// one to six, a row of 15 pixels each, the dots black (o)
const uint32_t Cubes::FACES[FACE_COUNT * FACE_SIZE] = {
	W, W, W, W, W, W, W, o, W, W, W, W, W, W, W,
	W, W, W, W, W, o, W, W, W, o, W, W, W, W, W,
	W, W, W, o, W, W, W, o, W, W, W, o, W, W, W,
	W, W, o, W, o, W, W, W, W, W, o, W, o, W, W,
	W, W, o, W, o, W, W, o, W, W, o, W, o, W, W,
	W, o, W, o, W, o, W, W, W, o, W, o, W, o, W,
};

#undef W
#undef o

Cubes::Cubes() {
	// as many cubes as fit with a gap between each two; the ends need no gap
	for (int n = 1; n <= MAX_CUBES; n++) {
		if ((int)resolution >= n * FACE_SIZE + (n - 1) * MIN_GAP)
			maxCount = n;
	}
	count = maxCount > 0 ? 1 : 0;

	for (int i = 0; i < MAX_CUBES; i++) {
		cubes[i] = new RotatingCube(*this, FACES, FACE_SIZE, FACE_COUNT);
		cubes[i]->edge = Edge::MIRROR;
		speed[i] = 0;
		remaining[i] = 0;
		lastFace[i] = (int)floor(cubes[i]->rotation * FACE_COUNT);
	}
}

Cubes::~Cubes() {
	for (int i = 0; i < MAX_CUBES; i++)
		delete cubes[i];
}

bool Cubes::stopped(int i) {
	return speed[i] == 0 && remaining[i] <= 0;
}

void Cubes::loop() {
	float dt = delta / 1000000.0f;

	if (stage == Stage::ROLLING) {
		bool allStopped = true;
		for (int i = 0; i < count; i++) {
			if (remaining[i] > 0) {
				cubes[i]->rotation = mod(cubes[i]->rotation + speed[i] * dt, 1.0f);
				remaining[i] -= dt;
				allStopped = false;
			} else if (speed[i] > 0) {
				speed[i] = max(speed[i] - DECELERATION * dt, 0);
				if (speed[i] == 0) {
					cubes[i]->rotation = mod(round(cubes[i]->rotation * FACE_COUNT) / FACE_COUNT, 1.0f);
					play(Sound::CHECKPOINT);
				} else {
					cubes[i]->rotation = mod(cubes[i]->rotation + speed[i] * dt, 1.0f);
					allStopped = false;
				}
			}

			int face = (int)floor(cubes[i]->rotation * FACE_COUNT) % FACE_COUNT;
			if (face != lastFace[i]) {
				lastFace[i] = face;
				play(Sound::TICK);
			}
		}

		if (allStopped)
			stage = Stage::IDLE;
	}

	for (uint32_t i = 0; i < resolution; i++)
		pixels[i] = Color::DARK_GREEN;

	if (count == 0)
		return;

	// what is left after the cubes and their gaps is shared out evenly, ends included
	float slack = max(0, (float)resolution - (count * FACE_SIZE + (count - 1) * MIN_GAP));
	float share = slack / (count + 1);
	float half = (FACE_SIZE - 1) / 2.0f;

	for (int i = 0; i < count; i++) {
		cubes[i]->position = round(share + half + i * (FACE_SIZE + MIN_GAP + share));
		cubes[i]->update();
	}

	// the rolling ones first, so that a mirrored overflow never paints over a cube that has landed
	for (int i = 0; i < count; i++) {
		if (!stopped(i))
			cubes[i]->render();
	}
	for (int i = 0; i < count; i++) {
		if (stopped(i))
			cubes[i]->render();
	}
}

void Cubes::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::LEFT_PRESS:
			if (stage == Stage::IDLE && maxCount > 0 && count > 1)
				count--;
			break;

		case Command::RIGHT_PRESS:
			if (stage == Stage::IDLE && maxCount > 0 && count < maxCount)
				count++;
			break;

		case Command::A_PRESS:
		case Command::B_PRESS:
		case Command::C_PRESS:
		case Command::D_PRESS:
		case Command::X_PRESS:
		case Command::Y_PRESS:
		case Command::Z_PRESS:
		case Command::W_PRESS:
		case Command::FIRE_PRESS:
		case Command::FIRE2_PRESS:
		case Command::UP_PRESS:
		case Command::DOWN_PRESS:
			if (stage == Stage::IDLE) {
				for (int i = 0; i < count; i++) {
					speed[i] = MIN_SPEED + rnd() * (MAX_SPEED - MIN_SPEED);
					remaining[i] = MIN_DURATION + rnd() * (MAX_DURATION - MIN_DURATION);
				}
				stage = Stage::ROLLING;
			}
			break;

		default:
			break;
	}
}
