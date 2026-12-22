#include "FlappyBird.h"

#include "Color.h"

static void birdBoost(Bird &bird) {
	bird.speed = 20.0f;
}

static void birdUpdate(Bird &bird, float dt, float maxPos) {
	bird.speed -= 20.0f * dt;
	bird.position += bird.speed * dt;
	if (bird.position < 0.0f)
		bird.position = 0.0f;
	if (bird.position > maxPos)
		bird.position = maxPos;
}

FlappyBird::FlappyBird() {
	float mid = resolution / 2.0f;
	bird.position = mid;
}

static void terrainUpdate(App &app, Terrain &terrain, float dt, float resolution) {
	float maxChange = terrain.speed * resolution * dt;
	float step = (app.rnd() * 2.0f - 1.0f) * maxChange;
	terrain.height += step;

	float minH = terrain.baseHeight - terrain.fluctuation * resolution;
	float maxH = terrain.baseHeight + terrain.fluctuation * resolution;
	if (terrain.height < minH)
		terrain.height = minH;
	if (terrain.height > maxH)
		terrain.height = maxH;
}

void FlappyBird::loop() {
	float dt = delta * 0.000001f;
	float t = time / 60.0f;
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

	terrainUpdate(*this, topTerrain, dt, resolution);
	terrainUpdate(*this, bottomTerrain, dt, resolution);
	birdUpdate(bird, dt, resolution - 1.0f);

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

void FlappyBird::command(Command command) {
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
			birdBoost(bird);
			break;

		default:
			break;
	}
}
