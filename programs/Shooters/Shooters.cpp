#include "Shooters.h"

#include <math.h>

#include "Color.h"

void Shooters::Spark::update(Shooters &game, float gravity) {
	if (velocity > 0.0f)
		velocity = fmaxf(0.0f, velocity - gravity * game.delta / 1000000);
	else if (velocity < 0.0f)
		velocity = fminf(0.0f, velocity + gravity * game.delta / 1000000);
	location += velocity * game.delta / 1000000;
}

Shooters::Shot::Shot(Shooters &game, float l) {
	location = l;
	timestamp = game.time;
	state = State::SHOT;
}

void Shooters::Shot::explode(Shooters &game) {
	for (int i = 0; i < SPARK_COUNT; i++) {
		int direction = game.rnd() < 0.5f ? -1 : 1;
		sparks[i].location = location;
		sparks[i].velocity = direction * RADIUS * game.resolution / (SPARK_DURATION / 1000000.0f) * (0.6f + game.rnd() * 0.8f);
	}
}

void Shooters::Shot::update(Shooters &game) {
	if (state == State::SHOT && game.time - timestamp >= SHOT_DURATION) {
		state = State::HIT;
		explode(game);
	}

	if (state == State::HIT) {
		for (int i = 0; i < SPARK_COUNT; i++)
			sparks[i].update(game, RADIUS * game.resolution / (SPARK_DURATION / 1000000.0f));
		if (game.time - timestamp >= SHOT_DURATION + SPARK_DURATION)
			state = State::DONE;
	}

	render(game);
}

void Shooters::Shot::render(Shooters &game) {
	if (state != State::HIT)
		return;

	float t = (float)(game.time - timestamp - SHOT_DURATION) / SPARK_DURATION;
	uint32_t color = game.scaleColor(Color::RED, fmaxf(0.0f, 1.0f - t * t));
	for (int i = 0; i < SPARK_COUNT; i++)
		game.blendMax((int)roundf(sparks[i].location), color);
}

Shooters::Target::Target(float l, uint32_t c, float s) {
	location = l;
	color = c;
	size = s;
}

void Shooters::Target::hit() {
	state = TargetState::HIT;
}

void Shooters::Target::show(Shooters &game) {
	fadeDirection = 1;
	fadeStartTime = game.time;
}

void Shooters::Target::hide(Shooters &game) {
	fadeDirection = -1;
	fadeStartTime = game.time;
}

void Shooters::Target::update(Shooters &game) {
	render(game);
}

void Shooters::Target::span(int &start, int &end) {
	float halfSize = size * visibility / 2.0f;
	start = (int)roundf(location - halfSize);
	end = (int)roundf(location + halfSize);
}

void Shooters::Target::put(Shooters &game, int i, uint32_t color) {
	if (i >= 0 && i < (int)game.resolution)
		game.pixels[i] = color;
}

void Shooters::Target::render(Shooters &game) {
	int start, end;
	span(start, end);
	uint32_t scaled = game.scaleColor(color, visibility);
	for (int i = start; i < end; i++)
		put(game, i, scaled);
}

Shooters::Duck::Duck(Shooters &game, float location, int direction) : Target(location, Color::GOLD, game.resolution * 0.08f) {
	speed = direction * game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
}

void Shooters::Duck::update(Shooters &game) {
	location += speed * game.delta / 1000000;
	render(game);
}

void Shooters::Duck::render(Shooters &game) {
	int start, end;
	span(start, end);
	int width = end - start;
	int beakStart = start + width / 3;
	int beakEnd = start + 2 * width / 3;
	uint32_t body = game.scaleColor(Color::GOLD, visibility);
	uint32_t beak = game.scaleColor(Color::CHOCOLATE, visibility);
	for (int i = start; i < end; i++)
		put(game, i, (i >= beakStart && i < beakEnd) ? beak : body);
}

Shooters::Crow::Crow(Shooters &game, float location) : Target(location, Color::DARK_SLATE_GRAY, game.resolution * 0.08f) {
	timestamp = game.time;
	patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
	moveStart = location;
	moveEnd = location;
}

void Shooters::Crow::update(Shooters &game) {
	if (actionState == State::RESTING && game.time - timestamp >= patience) {
		actionState = State::FLYING;
		timestamp = game.time;
		moveStart = location;
		float distance = game.randomRange(DISTANCE_MIN, DISTANCE_MAX) * game.resolution;
		moveEnd = location + (game.rnd() < 0.5f ? -distance : distance);
		speed = game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
	} else if (actionState == State::FLYING) {
		int direction = moveEnd < moveStart ? -1 : 1;
		location += direction * speed * game.delta / 1000000;
		if ((direction > 0 && location >= moveEnd) || (direction < 0 && location <= moveEnd)) {
			location = moveEnd;
			actionState = State::RESTING;
			timestamp = game.time;
			patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
		}
	}

	render(game);
}

void Shooters::Crow::render(Shooters &game) {
	int start, end;
	span(start, end);
	uint32_t body = game.scaleColor(color, visibility);
	uint32_t eye = game.scaleColor(Color::WHITE, visibility);

	if (actionState == State::FLYING) {
		int direction = moveEnd < moveStart ? -1 : 1;
		float sweep = (1.0f + sinf(game.time / 1000000.0f * WING_RATE * fabsf(speed))) / 2.0f;
		float tailExtension = sweep * (end - start);
		int tailStart = direction > 0 ? (int)roundf(start - tailExtension) : end;
		int tailEnd = direction > 0 ? start : (int)roundf(end + tailExtension);
		for (int i = tailStart; i < tailEnd; i++)
			put(game, i, body);
		int eyeIndex = (int)roundf(location) + direction;
		for (int i = start; i < end; i++)
			put(game, i, i == eyeIndex ? eye : body);
	} else {
		int eyeA = (int)floorf(location);
		int eyeB = eyeA + 1;
		for (int i = start; i < end; i++)
			put(game, i, (i == eyeA || i == eyeB) ? eye : body);
	}
}

Shooters::Cat::Cat(Shooters &game, float location) : Target(location, Color::CHOCOLATE, game.resolution * 0.12f) {
	timestamp = game.time;
	patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
	moveStart = location;
	moveEnd = location;
}

void Shooters::Cat::update(Shooters &game) {
	if (actionState == State::RESTING && game.time - timestamp >= patience) {
		actionState = State::MOVING;
		timestamp = game.time;
		moveStart = location;
		float distance = game.randomRange(DISTANCE_MIN, DISTANCE_MAX) * game.resolution;
		moveEnd = location + (game.rnd() < 0.5f ? -distance : distance);
		speed = game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
	} else if (actionState == State::MOVING) {
		int direction = moveEnd < moveStart ? -1 : 1;
		location += direction * speed * game.delta / 1000000;
		if ((direction > 0 && location >= moveEnd) || (direction < 0 && location <= moveEnd)) {
			location = moveEnd;
			actionState = State::RESTING;
			timestamp = game.time;
			patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
		}
	}

	render(game);
}

void Shooters::Cat::render(Shooters &game) {
	int start, end;
	span(start, end);
	int width = end - start;
	uint32_t orange = game.scaleColor(Color::CHOCOLATE, visibility);
	uint32_t brown = game.scaleColor(Color::PERU, visibility);
	for (int i = start; i < end; i++) {
		int segment = (i - start) * 5 / width;
		put(game, i, segment % 2 == 0 ? orange : brown);
	}
}

Shooters::Rat::Rat(Shooters &game, float location) : Target(location, Color::GRAY, game.resolution * 0.05f) {
	timestamp = game.time;
	patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
	moveStart = location;
	moveEnd = location;
}

void Shooters::Rat::update(Shooters &game) {
	if (actionState == State::RESTING && game.time - timestamp >= patience) {
		actionState = State::MOVING;
		timestamp = game.time;
		moveStart = location;
		float distance = game.randomRange(DISTANCE_MIN, DISTANCE_MAX) * game.resolution;
		moveEnd = location + (game.rnd() < 0.5f ? -distance : distance);
		speed = game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
	} else if (actionState == State::MOVING) {
		int direction = moveEnd < moveStart ? -1 : 1;
		location += direction * speed * game.delta / 1000000;
		if ((direction > 0 && location >= moveEnd) || (direction < 0 && location <= moveEnd)) {
			location = moveEnd;
			actionState = State::RESTING;
			timestamp = game.time;
			patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
		}
	}

	render(game);
}

void Shooters::Rat::render(Shooters &game) {
	int start, end;
	span(start, end);
	uint32_t body = game.scaleColor(Color::GRAY, visibility);
	uint32_t eye = game.scaleColor(Color::WHITE, visibility);
	int eyeA = (int)floorf(location);
	int eyeB = eyeA + 1;
	for (int i = start; i < end; i++)
		put(game, i, (i == eyeA || i == eyeB) ? eye : body);
}

Shooters::Pot::Pot(Shooters &game, float location, int direction) : Target(location, Color::DARK_GRAY, game.resolution * 0.15f) {
	speed = direction * game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
}

void Shooters::Pot::update(Shooters &game) {
	location += speed * game.delta / 1000000;
	render(game);
}

Shooters::Fly::Fly(Shooters &game, float location) : Target(location, Color::YELLOW, game.resolution * 0.03f) {
}

void Shooters::Fly::update(Shooters &game) {
	speed += game.randomRange(-ACCEL, ACCEL) * game.resolution * game.delta / 1000000;
	speed = fmaxf(-MAX_SPEED * game.resolution, fminf(MAX_SPEED * game.resolution, speed));
	location += speed * game.delta / 1000000;

	if (location <= 0.0f) {
		location = 0.0f;
		speed = fabsf(speed);
	} else if (location >= game.resolution - 1.0f) {
		location = game.resolution - 1.0f;
		speed = -fabsf(speed);
	}

	render(game);
}

void Shooters::Fly::render(Shooters &game) {
	put(game, (int)roundf(location), game.scaleColor(Color::YELLOW, visibility));
}

Shooters::Monkey::Monkey(Shooters &game, float location) : Target(location, Color::SADDLE_BROWN, game.resolution * 0.18f) {
	timestamp = game.time;
	patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
	moveStart = location;
	moveEnd = location;
}

void Shooters::Monkey::update(Shooters &game) {
	if (actionState == State::RESTING && game.time - timestamp >= patience) {
		actionState = State::MOVING;
		timestamp = game.time;
		moveStart = location;
		float distance = game.randomRange(DISTANCE_MIN, DISTANCE_MAX) * game.resolution;
		moveEnd = location + (game.rnd() < 0.5f ? -distance : distance);
		speed = game.randomRange(SPEED_MIN, SPEED_MAX) * game.resolution;
	} else if (actionState == State::MOVING) {
		int direction = moveEnd < moveStart ? -1 : 1;
		location += direction * speed * game.delta / 1000000;
		if ((direction > 0 && location >= moveEnd) || (direction < 0 && location <= moveEnd)) {
			location = moveEnd;
			actionState = State::RESTING;
			timestamp = game.time;
			patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
		}
	}

	render(game);
}

void Shooters::Monkey::render(Shooters &game) {
	int start, end;
	span(start, end);
	int width = end - start;
	int faceStart = start + width / 4;
	int faceEnd = start + 3 * width / 4;
	uint32_t body = game.scaleColor(Color::SADDLE_BROWN, visibility);
	uint32_t face = game.scaleColor(Color::TAN, visibility);
	int eyeA = (int)floorf(location);
	int eyeB = eyeA + 1;
	for (int i = start; i < end; i++) {
		if (i == eyeA || i == eyeB)
			put(game, i, body);
		else if (i >= faceStart && i < faceEnd)
			put(game, i, face);
		else
			put(game, i, body);
	}
}

Shooters::Frog::Frog(Shooters &game, float location) : Target(location, Color::GREEN, game.resolution * 0.06f) {
	timestamp = game.time;
	patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
	jumpStart = location;
	jumpEnd = location;
}

void Shooters::Frog::update(Shooters &game) {
	if (actionState == State::RESTING && game.time - timestamp >= patience) {
		actionState = State::JUMPING;
		timestamp = game.time;
		jumpStart = location;
		jumpEnd = location + game.randomRange(JUMP_DISTANCE_MIN, JUMP_DISTANCE_MAX) * game.resolution;
	} else if (actionState == State::JUMPING) {
		float t = fminf(1.0f, (float)(game.time - timestamp) / JUMP_DURATION);
		location = jumpStart + (jumpEnd - jumpStart) * game.easeOut(t);
		if (t >= 1.0f) {
			actionState = State::RESTING;
			timestamp = game.time;
			patience = (uint32_t)(game.randomRange(REST_MIN, REST_MAX) * 1000000);
			game.playCroak((int)(game.rnd() * 3));
		}
	}

	render(game);
}

void Shooters::Frog::render(Shooters &game) {
	int start, end;
	span(start, end);
	uint32_t body = game.scaleColor(Color::GREEN, visibility);
	uint32_t eye = game.scaleColor(Color::YELLOW_GREEN, visibility);
	int eyeA = (int)floorf(location);
	int eyeB = eyeA + 1;
	for (int i = start; i < end; i++)
		put(game, i, (i == eyeA || i == eyeB) ? eye : body);
}

Shooters::Balloon::Balloon(Shooters &game, float location) : Target(location, Color::ROYAL_BLUE, game.resolution * 0.3f) {
}

void Shooters::Balloon::update(Shooters &game) {
	velocity += game.randomRange(-ACCEL, ACCEL) * game.resolution * game.delta / 1000000;
	velocity = fmaxf(-MAX_SPEED * game.resolution, fminf(MAX_SPEED * game.resolution, velocity));
	location += velocity * game.delta / 1000000;

	if (location <= 0.0f) {
		location = 0.0f;
		velocity = fabsf(velocity);
	} else if (location >= game.resolution - 1.0f) {
		location = game.resolution - 1.0f;
		velocity = -fabsf(velocity);
	}

	render(game);
}

Shooters::Player::Player(Shooters &game) {
	location = game.resolution / 2.0f;
}

void Shooters::Player::shoot(Shooters &game) {
	for (int i = 0; i < SHOT_COUNT; i++) {
		if (shots[i].state == Shot::State::DONE) {
			shots[i] = Shot(game, location);
			return;
		}
	}
}

void Shooters::Player::update(Shooters &game) {
	if (state == State::AIM_LEFT)
		location -= SPEED * game.resolution * game.delta / 1000000;
	else if (state == State::AIM_RIGHT)
		location += SPEED * game.resolution * game.delta / 1000000;

	if (location <= 0.0f) {
		location = 0.0f;
		state = State::IDLE;
	} else if (location >= game.resolution - 1.0f) {
		location = game.resolution - 1.0f;
		state = State::IDLE;
	}

	for (int i = 0; i < SHOT_COUNT; i++) {
		if (shots[i].state != Shot::State::DONE)
			shots[i].update(game);
	}

	render(game);
}

void Shooters::Player::render(Shooters &game) {
	game.pixels[(int)roundf(location)] = Color::WHITE;
}

Shooters::Shooters() : player(*this), frog(*this, -0.1f * resolution) {
	frog.visibility = 1.0f;
	targets[0] = &frog;
}

float Shooters::randomRange(float min, float max) {
	return min + rnd() * (max - min);
}

float Shooters::easeOut(float t) {
	return 1.0f - (1.0f - t) * (1.0f - t);
}

void Shooters::blendMax(int index, uint32_t color) {
	if (index < 0 || index >= (int)resolution)
		return;
	uint32_t r = pixels[index] & 0xFF0000;
	uint32_t g = pixels[index] & 0x00FF00;
	uint32_t b = pixels[index] & 0x0000FF;
	if ((color & 0xFF0000) > r)
		r = color & 0xFF0000;
	if ((color & 0x00FF00) > g)
		g = color & 0x00FF00;
	if ((color & 0x0000FF) > b)
		b = color & 0x0000FF;
	pixels[index] = r | g | b;
}

uint32_t Shooters::scaleColor(uint32_t color, float factor) {
	uint32_t r = (uint32_t)(((color >> 16) & 0xFF) * factor);
	uint32_t g = (uint32_t)(((color >> 8) & 0xFF) * factor);
	uint32_t b = (uint32_t)((color & 0xFF) * factor);
	return (r << 16) | (g << 8) | b;
}

void Shooters::playCroak(int index) {
}

void Shooters::loop() {
	Game::loop();
	clear();
	for (int i = 0; i < TARGET_COUNT; i++)
		targets[i]->update(*this);
	player.update(*this);
}

void Shooters::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::FIRE_PRESS:
		case Command::FIRE2_PRESS:
			player.shoot(*this);
			break;

		case Command::LEFT_PRESS:
		case Command::UP_PRESS:
			player.state = Player::State::AIM_LEFT;
			break;

		case Command::RIGHT_PRESS:
		case Command::DOWN_PRESS:
			player.state = Player::State::AIM_RIGHT;
			break;

		case Command::LEFT_RELEASE:
		case Command::UP_RELEASE:
			if (player.state == Player::State::AIM_LEFT)
				player.state = Player::State::IDLE;
			break;

		case Command::RIGHT_RELEASE:
		case Command::DOWN_RELEASE:
			if (player.state == Player::State::AIM_RIGHT)
				player.state = Player::State::IDLE;
			break;

		default:
			break;
	}
}
