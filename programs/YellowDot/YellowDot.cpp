#include "YellowDot.h"

#include "Color.h"

void YellowDot::Actor::update(float dt) {
	if (speed == 0 || dt <= 0)
		return;
	accumulator += speed * dt;
	int whole = (int)accumulator;
	if (whole > 0) {
		accumulator -= whole;
		position += reverse ? -whole : whole;
	}
}

YellowDot::YellowDot() {
	playLevel();
}

// 0 on the first level, 1 on the last
float YellowDot::progress() {
	return level > 0 ? (float)(level - 1) / (LEVELS - 1) : 0.0f;
}

int YellowDot::pelletsLeft() {
	int count = 0;
	for (uint32_t i = 0; i < resolution; i++) {
		if (maze[i] != NONE)
			count++;
	}
	return count;
}

// the pellets shuffled over every fourth pixel, some of them magic, and the ghosts in the middle
void YellowDot::buildLevel() {
	if (level == 0)
		return;

	player = Actor();
	poweredUp = false;
	for (uint32_t i = 0; i < resolution; i++)
		maze[i] = NONE;

	int magic = START_MAGIC + (int)round((END_MAGIC - START_MAGIC) * progress());
	int positions[RESOLUTION];
	int count = 0;
	for (int p = 0; p < (int)resolution; p += GAP + 1)
		positions[count++] = p;
	for (int i = count - 1; i > 0; i--) {
		int j = (int)(rnd() * (i + 1));
		int swap = positions[i];
		positions[i] = positions[j];
		positions[j] = swap;
	}
	int total = resolution / (GAP + 1);
	for (int i = 0; i < total && i < count; i++)
		maze[positions[i]] = i < magic ? MAGIC : PELLET;

	int centre = resolution / 2;
	const Kind kinds[4] = { Kind::BLINKY, Kind::PINKY, Kind::INKY, Kind::CLYDE };
	const int spawns[4] = { centre - 2, centre, centre + 2, centre + 4 };
	for (int g = 0; g < 4; g++) {
		ghosts[g] = Ghost();
		ghosts[g].kind = kinds[g];
		ghosts[g].position = spawns[g];
		ghosts[g].speed = GHOST_SPEED;
	}
}

void YellowDot::moveToward(Ghost &ghost, int target, float dt) {
	if (target > ghost.position)
		ghost.reverse = false;
	else if (target < ghost.position)
		ghost.reverse = true;
	ghost.update(dt);
	if (ghost.position < 0)
		ghost.position = 0;
	else if (ghost.position > (int)resolution - 1)
		ghost.position = resolution - 1;
}

// each ghost hunts its own way; frightened, they all run for the far end
void YellowDot::updateGhost(Ghost &ghost, float dt) {
	if (poweredUp && !ghost.wasFrightened)
		ghost.frightenedTarget = ghost.position <= player.position ? resolution - 1 : 0;
	ghost.wasFrightened = poweredUp;

	int spacing = GAP + 1;
	int ahead = player.reverse ? -1 : 1;
	int target;

	switch (ghost.kind) {
		case Kind::BLINKY:
			// chases the player, and speeds up when few pellets are left
			if (!ghost.elroy) {
				int threshold = (int)round(ELROY_START_THRESHOLD + (ELROY_END_THRESHOLD - ELROY_START_THRESHOLD) * progress());
				if (pelletsLeft() <= threshold) {
					ghost.elroy = true;
					ghost.speed = GHOST_SPEED * ELROY_MULTIPLIER;
				}
			}
			target = poweredUp ? ghost.frightenedTarget : player.position;
			break;

		case Kind::PINKY:
			// aims four pellets ahead of the player
			target = poweredUp ? ghost.frightenedTarget : player.position + ahead * 4 * spacing;
			break;

		case Kind::INKY: {
			// aims past the point two pellets ahead, as far again as Blinky is from it
			int point = player.position + ahead * 2 * spacing;
			target = ghosts[0].alive ? 2 * point - ghosts[0].position : point;
			if (poweredUp)
				target = ghost.frightenedTarget;
			break;
		}

		case Kind::CLYDE:
		default:
			// chases from afar, runs home when close
			target = abs(ghost.position - player.position) > 8 * spacing ? player.position : 0;
			if (poweredUp)
				target = ghost.frightenedTarget;
			break;
	}

	moveToward(ghost, target, dt);
}

void YellowDot::render() {
	for (uint32_t i = 0; i < resolution; i++)
		pixels[i] = maze[i] == MAGIC ? Color::GREEN : maze[i] == PELLET ? darker(Color::GREEN) : Color::BLACK;

	if (player.position >= 0 && player.position < (int)resolution)
		pixels[player.position] = poweredUp ? Color::MAGENTA : Color::YELLOW;

	const uint32_t colors[4] = { Color::RED, Color::PINK, Color::CYAN, Color::ORANGE };
	for (int g = 0; g < 4; g++) {
		if (ghosts[g].alive && ghosts[g].position >= 0 && ghosts[g].position < (int)resolution)
			pixels[ghosts[g].position] = poweredUp ? Color::BLUE : colors[g];
	}
}

void YellowDot::loop() {
	Game::loop();

	if (delayTime > 0) {
		render();
		return;
	}

	if (pendingLevel) {
		pendingLevel = false;
		nextLevel();
		return;
	}
	if (pendingRestart) {
		pendingRestart = false;
		playLevel();
		return;
	}

	float dt = delta / 1000000.0f;
	player.update(dt);
	player.position = ((player.position % (int)resolution) + (int)resolution) % (int)resolution;

	if (maze[player.position] != NONE) {
		if (maze[player.position] == MAGIC) {
			poweredUp = true;
			powerUpEndTime = time + POWER_UP_DURATION;
		}
		maze[player.position] = NONE;
	}
	if (poweredUp && time >= powerUpEndTime)
		poweredUp = false;

	for (int g = 0; g < 4; g++) {
		if (ghosts[g].alive)
			updateGhost(ghosts[g], dt);
	}

	for (int g = 0; g < 4; g++) {
		if (!ghosts[g].alive || ghosts[g].position != player.position)
			continue;
		if (poweredUp) {
			ghosts[g].alive = false;
			continue;
		}
		// caught: the same level again, with fresh lives when they run out
		lives--;
		if (lives <= 0)
			lives = 3;
		pendingRestart = true;
		delayTime = 1000000;
		render();
		return;
	}

	if (pelletsLeft() == 0 && (int)level < LEVELS) {
		pendingLevel = true;
		delayTime = 1000000;
	}

	render();
}

void YellowDot::updateMovement() {
	if (moveUp && !moveDown) {
		player.reverse = false;
		player.speed = PLAYER_SPEED;
	} else if (moveDown && !moveUp) {
		player.reverse = true;
		player.speed = PLAYER_SPEED;
	} else {
		player.speed = 0;
	}
}

void YellowDot::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::A_PRESS:
		case Command::UP_PRESS:
			moveUp = true;
			moveDown = false;
			break;
		case Command::A_RELEASE:
		case Command::UP_RELEASE:
			moveUp = false;
			break;
		case Command::C_PRESS:
		case Command::DOWN_PRESS:
			moveDown = true;
			moveUp = false;
			break;
		case Command::C_RELEASE:
		case Command::DOWN_RELEASE:
			moveDown = false;
			break;
		default:
			return;
	}
	updateMovement();
}
