#include "Golf.h"

#include <math.h>

#include "Color.h"

bool Golf::Hole::contains(float l) {
	return fabsf(l - location) <= radius;
}

void Golf::Hole::render(Golf &game) {
	int center = (int)roundf(location - game.viewportOffset);
	int span = (int)roundf(radius);
	for (int i = center - span; i <= center + span; i++) {
		if (i >= 0 && i < (int)game.resolution)
			game.pixels[i] = i == center ? Color::BLACK : 0x003300;
	}
}

bool Golf::Obstacle::contains(float l) {
	return l >= location && l < location + size;
}

float Golf::Obstacle::speedFactor() {
	switch (type) {
		case Type::SAND: return 0.5f;
		case Type::LAKE: return 0.25f;
		default: return 1.0f;
	}
}

void Golf::Obstacle::render(Golf &game) {
	uint32_t color;
	switch (type) {
		case Type::SAND: color = 0x998033; break;
		case Type::LAKE: color = Color::CYAN; break;
		default: color = Color::GRAY; break;
	}
	int start = (int)roundf(location - game.viewportOffset);
	for (int i = 0; i < size; i++) {
		if (start + i >= 0 && start + i < (int)game.resolution)
			game.pixels[start + i] = color;
	}
}

void Golf::Ball::hit(float angle, float speed, int direction) {
	vx = speed * cosf(angle) * direction;
	vy = speed * sinf(angle);
	height = 0.0f;
	apex = 0.0f;
	isFlying = true;
}

void Golf::Ball::update(Golf &game) {
	if (!isFlying)
		return;
	if (height > apex)
		apex = height;
	if (apex > 0.0f) {
		float drag = 1.0f - DRAG * (1.0f - height / apex) * game.delta / 1000000;
		vx *= drag > 0.0f ? drag : 0.0f;
	}
	vy -= GRAVITY * game.delta / 1000000;
	location += vx * game.delta / 1000000;
	height += vy * game.delta / 1000000;
	if (height <= 0.0f) {
		height = 0.0f;
		isFlying = false;
	}
}

void Golf::Ball::render(Golf &game) {
	if (!visible)
		return;

	int pixel = (int)roundf(location - game.viewportOffset);
	int center = game.resolution / 2;
	float heightFraction = height / (game.resolution / 4.0f * HEIGHT_MARGIN);
	if (heightFraction > 1.0f)
		heightFraction = 1.0f;

	if (heightFraction > 0.0f && center > 0) {
		int shadowDistance = (int)roundf(fabsf((float)(pixel - center)) / center * MAX_SHADOW * heightFraction);
		int shadowPixel = pixel < center ? pixel + shadowDistance : pixel - shadowDistance;
		if (shadowPixel >= 0 && shadowPixel < (int)game.resolution)
			game.pixels[shadowPixel] = 0x333333;
	}

	if (pixel >= 0 && pixel < (int)game.resolution)
		game.pixels[pixel] = Color::WHITE;
}

void Golf::Player::startCharge(Golf &game) {
	if (state != State::AIMING || ball.isFlying)
		return;
	charging = true;
	chargeStartTime = game.time;
}

void Golf::Player::release(Golf &game) {
	if (!charging)
		return;
	charging = false;
	holed = false;
	int direction = game.holes[game.currentHole].location < ball.location ? -1 : 1;
	ball.hit(MAX_ANGLE * power, power * game.maxSpeed, direction);
}

void Golf::Player::walk(Golf &game) {
	Obstacle *terrain = game.terrainAt(location);
	float step = speed * (terrain ? terrain->speedFactor() : 1.0f) * game.delta / 1000000;
	float remaining = walkTarget - location;

	if (fabsf(remaining) > step) {
		location += remaining < 0.0f ? -step : step;
		return;
	}

	location = walkTarget;
	if (holed) {
		ball.location = walkTarget;
		ball.visible = true;
		state = State::ADVANCING;
	} else {
		state = State::AIMING;
	}
	holed = false;
}

void Golf::Player::update(Golf &game) {
	bool wasFlying = ball.isFlying;
	ball.update(game);
	ball.render(game);

	if (wasFlying && !ball.isFlying) {
		Hole &hole = game.holes[game.currentHole];
		holed = hole.contains(ball.location);
		if (holed) {
			ball.visible = false;
			walkTarget = hole.location + TEE_OFFSET_FRACTION * game.resolution;
		} else {
			walkTarget = ball.location;
		}
	}

	if (state == State::AIMING) {
		if (!ball.isFlying && location != ball.location) {
			state = State::WALKING;
			charging = false;
		} else if (charging) {
			power = 0.5f - 0.5f * cosf((game.time - chargeStartTime) / 1000000.0f * POWER_FREQUENCY * 2.0f * (float)M_PI);
		}
	} else if (state == State::WALKING) {
		walk(game);
	}
}

void Golf::Player::render(Golf &game) {
	int direction = game.holes[game.currentHole].location < location ? -1 : 1;

	int pixel = (int)roundf(location - game.viewportOffset);
	if (location == ball.location)
		pixel -= direction;
	if (pixel >= 0 && pixel < (int)game.resolution)
		game.pixels[pixel] = Color::BLUE;

	if (!charging)
		return;
	int fillCount = (int)roundf(power * BAR_LENGTH);
	for (int i = 0; i < fillCount; i++) {
		int barPixel = pixel - direction * (i + 1);
		if (barPixel >= 0 && barPixel < (int)game.resolution)
			game.pixels[barPixel] = Color::LIGHT_GRAY;
	}
}

Golf::Golf() {
	maxSpeed = sqrtf(resolution * Ball::GRAVITY);
	fieldLength = FIELD_SCREENS * resolution;
	scrollSpeed = fieldLength / SCROLL_SECONDS;

	float playerStart = resolution / 5.0f;
	float gap = resolution * 3 / 5.0f;
	for (int i = 0; i < HOLE_COUNT; i++) {
		float t = (float)i / (HOLE_COUNT - 1);
		holes[i].location = playerStart + gap * (i + 1);
		holes[i].radius = resolution * (START_RADIUS_FRACTION + (END_RADIUS_FRACTION - START_RADIUS_FRACTION) * t);
	}
	placeObstacles();

	player.location = playerStart;
	player.walkTarget = playerStart;
	player.ball.location = playerStart;
	player.speed = resolution / Player::WALK_SECONDS_PER_SCREEN;
}

void Golf::placeObstacles() {
	for (int i = 0; i < HOLE_COUNT - 1; i++) {
		float from = holes[i].location;
		float to = holes[i + 1].location;
		float t = (float)i / (HOLE_COUNT - 2);
		int count = (int)roundf(t * MAX_OBSTACLES_PER_GAP);
		int typeCount = t > 2.0f / 3 ? 3 : (t > 1.0f / 3 ? 2 : 1);

		int first = obstacleCount;
		for (int j = 0; j < count; j++) {
			Obstacle obstacle;
			int type = (int)(rnd() * typeCount);
			obstacle.type = (Obstacle::Type)(type < typeCount ? type : typeCount - 1);
			obstacle.size = resolution * BASE_OBSTACLE_SIZE_FRACTION * (0.6f + t * 0.8f) * (0.7f + rnd() * 0.6f);
			float room = to - from - obstacle.size;

			for (int attempt = 0; attempt < 20; attempt++) {
				obstacle.location = from + rnd() * (room > 0.0f ? room : 0.0f);
				if (fits(obstacle, first)) {
					obstacles[obstacleCount++] = obstacle;
					break;
				}
			}
		}
	}
}

bool Golf::fits(Obstacle &obstacle, int first) {
	for (int i = first; i < obstacleCount; i++) {
		Obstacle &other = obstacles[i];
		bool needsClearance = obstacle.type == Obstacle::Type::CONCRETE || other.type == Obstacle::Type::CONCRETE;
		float clearance = needsClearance ? resolution * CONCRETE_CLEARANCE_FRACTION : 0.0f;
		if (obstacle.location < other.location + other.size + clearance && other.location < obstacle.location + obstacle.size + clearance)
			return false;
	}
	return true;
}

Golf::Obstacle *Golf::terrainAt(float location) {
	for (int i = 0; i < obstacleCount; i++) {
		if (obstacles[i].contains(location))
			return &obstacles[i];
	}
	return nullptr;
}

void Golf::updateViewport() {
	if (player.ball.isFlying || player.state == Player::State::WALKING) {
		float hole = holes[currentHole].location;
		float low = fminf(hole, fminf(player.location, player.ball.location));
		float high = fmaxf(hole, fmaxf(player.location, player.ball.location));
		viewportOffset = (low + high) / 2 - resolution / 2.0f;
	} else if (player.state == Player::State::ADVANCING && currentHole < HOLE_COUNT - 1) {
		float target = (player.location + holes[currentHole + 1].location) / 2 - resolution / 2.0f;
		float step = player.speed * delta / 1000000;
		float remaining = target - viewportOffset;
		if (fabsf(remaining) <= step) {
			viewportOffset = target;
			currentHole += 1;
			player.state = Player::State::AIMING;
		} else {
			viewportOffset += remaining < 0.0f ? -step : step;
		}
	} else {
		viewportOffset += scrollDirection * scrollSpeed * delta / 1000000;
	}
	viewportOffset = fmaxf(0.0f, fminf(fieldLength - resolution, viewportOffset));
}

void Golf::loop() {
	Game::loop();
	updateViewport();

	for (uint32_t i = 0; i < resolution; i++)
		pixels[i] = Color::DARK_GREEN;
	for (int i = 0; i < obstacleCount; i++)
		obstacles[i].render(*this);
	for (int i = 0; i < HOLE_COUNT; i++)
		holes[i].render(*this);

	player.update(*this);
	player.render(*this);
}

void Golf::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::FIRE_PRESS:
			player.startCharge(*this);
			break;

		case Command::FIRE_RELEASE:
			player.release(*this);
			break;

		case Command::LEFT_PRESS:
			scrollDirection = -1;
			break;

		case Command::RIGHT_PRESS:
			scrollDirection = 1;
			break;

		case Command::LEFT_RELEASE:
			if (scrollDirection == -1)
				scrollDirection = 0;
			break;

		case Command::RIGHT_RELEASE:
			if (scrollDirection == 1)
				scrollDirection = 0;
			break;

		default:
			break;
	}
}
