#include "Stack.h"

#include "Bleep.h"
#include "Color.h"
#include "Sound.h"

const uint32_t Stack::COLORS[4] = { Color::RED, Color::GREEN, Color::BLUE, Color::YELLOW };

// v0's major scale, as semitones from C0 (C4 = 48, A4 = 57)
const int Stack::SCALE[15] = { 48, 50, 52, 53, 55, 57, 59, 60, 62, 64, 65, 67, 69, 71, 72 };

Stack::Dot::Dot(Stack &game, uint32_t color, int gap) {
	this->program = &game;
	this->size = EXPLOSION_DIAMETER;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	this->color = color;
	this->gap = gap;
}

void Stack::Dot::explode() {
	exploding = true;
	explosionTime = game->levelTime;
}

void Stack::Dot::update() {
	clear();
	int centre = (size - 1) / 2;

	if (!exploding) {
		pixels[centre] = color;
		return;
	}

	float t = (float)(game->levelTime - explosionTime) / EXPLOSION_DURATION;
	if (t >= 1.0f) {
		gone = true;
		return;
	}
	float brightness = 1.0f - t;
	float radius = (EXPLOSION_DIAMETER - 1) / 2.0f * (1.0f - (1.0f - t) * (1.0f - t));
	for (int deg = 0; deg < 10; deg++) {
		int offset = (int)program->floor(radius * program->cos(deg * 18.0f * PI / 180.0f) + 0.5f);
		int index = centre + offset;
		if (index >= 0 && index < (int)size)
			pixels[index] = dim(color, brightness);
	}
}

Stack::Bullet::Bullet(Stack &game, uint32_t color) {
	this->program = &game;
	this->size = 20;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	this->color = color;
	timestamp = game.levelTime;
	align = Align::BACKWARD;
}

void Stack::Bullet::update() {
	position = (game->levelTime - timestamp) / 1000000.0f * SPEED;
	for (uint32_t i = 0; i < size; i++)
		pixels[i] = dim(color, (i + 1) / 21.0f);
}

Stack::Stack() {
	startDots = resolution / 20 > 1 ? resolution / 20 : 1;
	endDots = resolution / 4 > 1 ? resolution / 4 : 1;
	startGap = resolution / 40 > 1 ? resolution / 40 : 1;
	levels = endDots - startDots;

	Bleep bleep;
	bleep.waveform = WaveformType::SINUS;
	bleep.frequency = 440.0f * pow(2.0f, (SCALE[(int)(rnd() * 15)] - 57) / 12.0f);
	bleep.volume = 0.4f;
	bleep.envelope.sustain = 1.0f;
	bleep.envelope.duration = 1000000;
	play(bleep);
}

Stack::~Stack() {
	clearDots();
	clearBullets();
}

void Stack::clearDots() {
	for (int i = 0; i < dotCount; i++)
		delete dots[i];
	dotCount = 0;
}

void Stack::clearBullets() {
	for (int i = 0; i < bulletCount; i++)
		delete bullets[i];
	bulletCount = 0;
}

void Stack::removeDot(int index) {
	delete dots[index];
	for (int i = index; i < dotCount - 1; i++)
		dots[i] = dots[i + 1];
	dotCount--;
}

void Stack::removeBullet(int index) {
	delete bullets[index];
	for (int i = index; i < bulletCount - 1; i++)
		bullets[i] = bullets[i + 1];
	bulletCount--;
}

// a longer snake every level, up to endDots, never two dots of the same color in a row
void Stack::buildSnake() {
	clearDots();
	int count = startDots + (int)level - 1;
	if (count > endDots)
		count = endDots;

	uint32_t previous = 0;
	for (int n = 0; n < count; n++) {
		uint32_t color = previous;
		while (color == previous)
			color = COLORS[(int)(rnd() * colors)];
		dots[dotCount++] = new Dot(*this, color, startGap);
		previous = color;
	}
	snakePosition = resolution;
}

void Stack::buildLevel() {
	if (level == 0)
		return;
	buildSnake();
	snakeRemainder = 0.0f;
	clearBullets();
}

void Stack::renderSelectEntry(int x, int w, int count, bool lit) {
	int base = w / count;
	int rest = w - base * count;
	int cx = x;
	for (int i = 0; i < count; i++) {
		int cw = base + (i < rest ? 1 : 0);
		uint32_t color = lit ? COLORS[i] : darker(COLORS[i]);
		for (int p = cx; p < cx + cw; p++)
			pixels[p] = color;
		cx += cw;
	}
}

// the start: three colors or four, the chosen one lit
void Stack::renderSelect() {
	int unit = resolution / 7;
	int pad = (resolution - 7 * unit) / 2;
	clear();
	renderSelectEntry(pad + unit, 2 * unit, 3, selected == 0);
	renderSelectEntry(pad + 4 * unit, 2 * unit, 4, selected == 1);
}

void Stack::render() {
	clear();
	float at = snakePosition;
	for (int i = 0; i < dotCount; i++) {
		dots[i]->position = at;
		dots[i]->render();
		if (!dots[i]->exploding)
			at += 1 + dots[i]->gap;
	}
	for (int i = 0; i < bulletCount; i++)
		bullets[i]->render();
}

void Stack::loop() {
	Game::loop();

	if (delayTime > 0)
		return;

	if (level == 0) {
		renderSelect();
		return;
	}

	// the snake reached the player last time: the same level again
	if (snakePosition <= 0) {
		playLevel();
		return;
	}
	if (dotCount == 0) {
		nextLevel();
		return;
	}

	float progress = levels > 0 ? (float)(level - 1) / levels : 1.0f;
	if (progress > 1.0f)
		progress = 1.0f;
	float speed = START_SPEED + (END_SPEED - START_SPEED) * progress;
	snakeRemainder += speed * delta / 1000000.0f;
	int whole = (int)snakeRemainder;

	if (whole > 0) {
		snakePosition -= whole;
		snakeRemainder -= whole;
		int at = snakePosition;
		for (int i = 0; i < dotCount; i++) {
			at += 1 + dots[i]->gap;
			if (at == (int)resolution - 1) {
				play(Sound::SPAWN);
				break;
			}
		}
	}

	if (snakePosition <= 0) {
		play(Sound::FAILURE);
		clearBullets();
		delayTime = 4000000;
		return;
	}

	for (int i = 0; i < bulletCount; i++)
		bullets[i]->update();
	for (int i = 0; i < dotCount; i++)
		dots[i]->update();

	for (int i = dotCount - 1; i >= 0; i--) {
		if (dots[i]->gone)
			removeDot(i);
	}
	for (int i = bulletCount - 1; i >= 0; i--) {
		if (bullets[i]->position >= resolution)
			removeBullet(i);
	}

	Dot *head = nullptr;
	for (int i = 0; i < dotCount; i++) {
		if (!dots[i]->exploding) {
			head = dots[i];
			break;
		}
	}

	if (bulletCount > 0 && head && bullets[0]->position >= snakePosition) {
		uint32_t color = bullets[0]->color;
		removeBullet(0);
		if (color == head->color) {
			head->explode();
			snakePosition += 1 + head->gap;
			play(Sound::EXPLOSION);
		} else if (dotCount < MAX_DOTS) {
			for (int i = dotCount; i > 0; i--)
				dots[i] = dots[i - 1];
			dots[0] = new Dot(*this, color, 0);
			dotCount++;
			snakePosition -= 1;
			play(Sound::WARNING);
		}
	}

	if (dotCount == 0) {
		play(Sound::SUCCESS);
		delayTime = 4000000;
		return;
	}

	render();
}

void Stack::command(uint8_t pad, Command command) {
	if (level == 0) {
		switch (command) {
			case Command::A_PRESS:
			case Command::B_PRESS:
			case Command::LEFT_PRESS:
			case Command::RIGHT_PRESS:
			case Command::UP_PRESS:
			case Command::DOWN_PRESS:
				selected = 1 - selected;
				break;

			case Command::C_PRESS:
			case Command::D_PRESS:
			case Command::FIRE_PRESS:
			case Command::FIRE2_PRESS:
				colors = selected == 0 ? 3 : 4;
				playLevel();
				break;

			default:
				break;
		}
		return;
	}

	int index;
	switch (command) {
		case Command::A_PRESS: index = 0; break;
		case Command::B_PRESS: index = 1; break;
		case Command::C_PRESS: index = 2; break;
		case Command::D_PRESS: index = 3; break;
		default: return;
	}
	if (index >= colors || bulletCount >= MAX_BULLETS)
		return;

	bullets[bulletCount++] = new Bullet(*this, COLORS[index]);
	play(Sound::SHOOT);
}
