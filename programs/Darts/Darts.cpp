#include "Darts.h"

#include "Color.h"

const float Darts::RADII[RINGS] = { 0.1f, 0.3f, 0.6f, 1.0f };
const int Darts::SCORES[RINGS] = { 50, 25, 10, 5 };

Darts::Darts() {
	colors[0] = Color::RED;
	colors[1] = darker(Color::YELLOW);
	colors[2] = darker(Color::GREEN);
	colors[3] = Color::BLUE;
	needle = resolution / 2.0f;
}

// 0 on the first level, 1 on the last, rising slowly at first
float Darts::eased() {
	float t = level > 0 ? (float)(level - 1) / (LEVELS - 1) : 0.0f;
	return pow(t, EASE_POWER);
}

float Darts::halfWidth() {
	float scale = START_SCALE + (END_SCALE - START_SCALE) * eased();
	return resolution * BOARD_SIZE / 2.0f * scale;
}

int Darts::hit(float position) {
	float half = halfWidth();
	float distance = abs(position - resolution / 2.0f);
	for (int r = 0; r < RINGS; r++) {
		if (distance < RADII[r] * half)
			return SCORES[r];
	}
	return 0;
}

void Darts::buildLevel() {
	throwsLeft = DARTS_PER_LEVEL;
}

void Darts::throwDart() {
	sweeping = false;
	score += hit(needle);
	thrown++;
	throwsLeft--;

	if (throwsLeft <= 0 && level >= LEVELS) {
		phase = Phase::COMPLETE;
		return;
	}
	phase = Phase::IDLE;
}

void Darts::renderBoard() {
	float half = halfWidth();
	float centre = resolution / 2.0f;
	int start = (int)max(0.0f, round(centre - half));
	int end = (int)min(resolution - 1.0f, round(centre + half));
	for (int i = start; i <= end; i++) {
		float distance = abs(i - centre);
		for (int r = 0; r < RINGS; r++) {
			if (distance < RADII[r] * half) {
				pixels[i] = colors[r];
				break;
			}
		}
	}
}

// a bar a fifth of the strip long, filling up with value, its last pixel partly lit
void Darts::renderBar(int value, int maxValue, uint32_t color, bool fromEnd) {
	int length = (int)round(BAR_SIZE * resolution);
	uint32_t half = ((color >> 1) & 0x7F7F7F);
	float fill = (length - 1) * ((float)value / maxValue);
	int full = (int)min(length - 1.0f, floor(fill));
	uint32_t r = (color >> 16) & 0xFF;
	uint32_t g = (color >> 8) & 0xFF;
	uint32_t b = color & 0xFF;
	float intensity = 0.5f + 0.5f * (fill - full);
	uint32_t edge = ((uint32_t)(r * intensity) << 16) | ((uint32_t)(g * intensity) << 8) | (uint32_t)(b * intensity);

	for (int i = 0; i < length; i++) {
		uint32_t c = i == 0 || i <= full ? color : i == full + 1 ? edge : half;
		pixels[fromEnd ? resolution - 1 - i : i] = c;
	}
}

void Darts::render() {
	clear();
	renderBoard();

	// the score climbs through the board's colors, a quarter of the best score each
	int maxScore = SCORES[0] * LEVELS * DARTS_PER_LEVEL;
	float quarter = maxScore / 4.0f;
	int rank = (int)min(3.0f, floor(score / quarter));
	renderBar((int)(score - rank * quarter), (int)quarter, colors[RINGS - 1 - rank], true);

	renderBar(thrown, LEVELS * DARTS_PER_LEVEL, Color::YELLOW, false);

	int p = (int)round(needle);
	if (p >= 0 && p < (int)resolution)
		pixels[p] = Color::WHITE;
}

void Darts::loop() {
	Game::loop();
	if (phase == Phase::PLAY && sweeping) {
		float speed = START_SPEED + (END_SPEED - START_SPEED) * eased();
		needlePhase += delta / 1000000.0f * speed;
		float half = resolution / 2.0f;
		needle = half + half * sin(needlePhase);
	}
	render();
}

void Darts::command(uint8_t pad, Command command) {
	if (command != Command::FIRE_PRESS)
		return;

	if (phase == Phase::IDLE) {
		if (level == 0)
			playLevel();
		else if (throwsLeft <= 0)
			nextLevel();
		phase = Phase::PLAY;
		sweeping = true;
	} else if (phase == Phase::PLAY) {
		throwDart();
	}
}
