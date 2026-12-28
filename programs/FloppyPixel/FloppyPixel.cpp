#include "FloppyPixel.h"

#include "Color.h"

void FloppyPixel::Bird::boost() {
	speed = 20.0f;
}

void FloppyPixel::Bird::update(FloppyPixel &game) {
	speed -= 20.0f * game.delta / 1000000;
	position += speed * game.delta / 1000000;
	if (position < 0.0f)
		position = 0.0f;
	if (position > game.resolution - 1.0f)
		position = game.resolution - 1.0f;
}

FloppyPixel::FloppyPixel() {
	float mid = resolution / 2.0f;
	bird.position = mid;
}

void FloppyPixel::Terrain::update(FloppyPixel &game) {
	height += (game.rnd() * 2.0f - 1.0f) * speed * game.resolution * game.delta / 1000000;

	float minH = baseHeight - fluctuation * game.resolution;
	float maxH = baseHeight + fluctuation * game.resolution;
	if (height < minH)
		height = minH;
	if (height > maxH)
		height = maxH;
}

void FloppyPixel::loop() {
	Game::loop();
	float t = time / 60000000.0f;
	if (t > 1.0f)
		t = 1.0f;

	gap = 0.5f - (0.5f - 0.2f) * t;
	fluctuation = 0.0f + (0.3f - 0.0f) * t;

	topTerrain.fluctuation = 0.0f + (0.15f - 0.0f) * t;
	bottomTerrain.fluctuation = topTerrain.fluctuation;

	topTerrain.speed = 0.1f + (1.0f - 0.1f) * t;
	bottomTerrain.speed = topTerrain.speed;

	float gapCenter = gapPosition * resolution;
	float gapSize = gap * resolution;

	topTerrain.baseHeight = resolution - (gapCenter + gapSize / 2.0f);
	bottomTerrain.baseHeight = gapCenter - gapSize / 2.0f;

	topTerrain.update(*this);
	bottomTerrain.update(*this);
	bird.update(*this);

	for (uint32_t i = 0; i < resolution; i++)
		pixels[i] = 0x00007F;

	int topHeight = (int)(topTerrain.height + 0.5f);
	for (int i = 0; i < topHeight; i++)
		pixels[resolution - 1 - i] = Color::RED;

	int bottomHeight = (int)(bottomTerrain.height + 0.5f);
	for (int i = 0; i < bottomHeight; i++)
		pixels[i] = Color::RED;

	int birdIdx = (int)(bird.position + 0.5f);
	if (birdIdx >= 0 && birdIdx < (int)resolution)
		pixels[birdIdx] = Color::YELLOW;
}

void FloppyPixel::command(uint8_t pad, Command command) {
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
			bird.boost();
			break;

		default:
			break;
	}
}
