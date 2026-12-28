#include "Brontosaurus.h"

#include <stdlib.h>

void Brontosaurus::Player::jump() {
	if (!isJumping) {
		isJumping = true;
		speed = JUMP_SPEED;
	}
}

void Brontosaurus::Player::update(Brontosaurus &game) {
	if (!isJumping)
		return;
	speed -= GRAVITY * game.delta / 1000000;
	height += speed * game.delta / 1000000;
	if (height <= 0.0f) {
		height = 0.0f;
		speed = 0.0f;
		isJumping = false;
	}
}

void Brontosaurus::Player::render(Brontosaurus &game) {
	int size = LOW_SIZE + (int)(height * (HIGH_SIZE - LOW_SIZE));
	if (size % 2 == 0)
		size += 1;
	uint32_t color = (uint32_t)(0x99 + (0xFF - 0x99) * height) << 8;

	int start = (int)(game.resolution * 0.3f) - size / 2;
	for (int i = start; i < start + size; i++) {
		if (i >= 0 && i < (int)game.resolution)
			game.pixels[i] = color;
	}
}

void Brontosaurus::Obstacle::render(Brontosaurus &game, int position) {
	int size = LOW_SIZE + (int)(height * (HIGH_SIZE - LOW_SIZE));
	if (size % 2 == 0)
		size += 1;
	uint32_t color = (uint32_t)(0x99 + (0xCC - 0x99) * height) * 0x010101;

	int start = position - size / 2;
	for (int i = start; i < start + size; i++) {
		if (i >= 0 && i < (int)game.resolution)
			game.pixels[i] = color;
	}

	int center = game.resolution / 2;
	int shadowSize = game.abs(position - center) * size / center;
	int shadowStart = position < center ? start + size : start - shadowSize;
	for (int i = shadowStart; i < shadowStart + shadowSize; i++) {
		if (i >= 0 && i < (int)game.resolution)
			game.pixels[i] = 0x333333;
	}
}

void Brontosaurus::loop() {
	Game::loop();
	player.update(*this);

	positionRemainder += SPEED * delta / 1000000;
	while (positionRemainder >= 1.0f) {
		positionRemainder -= 1.0f;

		for (uint32_t i = 0; i < resolution - 1; i++)
			obstacles[i] = obstacles[i + 1];
		obstacles[resolution - 1].height = 0.0f;

		gap -= 1;
		if (gap <= 0) {
			obstacles[resolution - 1].height = MIN_HEIGHT + rnd() * (MAX_HEIGHT - MIN_HEIGHT);
			gap = MIN_GAP + (int)(rnd() * (MAX_GAP - MIN_GAP + 1));
		}
	}

	clear();
	for (uint32_t i = 0; i < resolution; i++) {
		if (obstacles[i].height > 0.0f)
			obstacles[i].render(*this, i);
	}
	player.render(*this);
}

void Brontosaurus::command(uint8_t pad, Command command) {
	switch (command) {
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
		case Command::LEFT_PRESS:
		case Command::RIGHT_PRESS:
			player.jump();
			break;

		default:
			break;
	}
}
