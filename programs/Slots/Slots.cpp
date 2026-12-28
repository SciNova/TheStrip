#include "Slots.h"

#include "Bleep.h"
#include "Color.h"
#include "Sound.h"

const float Slots::FRUIT_SIZE[] = {
	0.3f,  // APPLE
	0.7f,  // BANANA
	0.6f,  // GRAPE
	0.6f,  // ORANGE
	0.4f,  // CHERRY
	0.5f,  // LEMON
	0.8f,  // WATERMELON
	0.2f,  // BLACKBERRY
	0.45f, // STRAWBERRY
};

const uint32_t Slots::FRUIT_COLOR[] = {
	Color::GREEN,   // APPLE
	Color::GOLD,    // BANANA
	Color::PURPLE,  // GRAPE
	Color::ORANGE,  // ORANGE
	Color::RED,     // CHERRY
	Color::YELLOW,  // LEMON
	Color::GREEN,   // WATERMELON
	Color::INDIGO,  // BLACKBERRY
	Color::CRIMSON, // STRAWBERRY
};

const int Slots::FRUIT_SCALE_POSITION[] = {
	5, // APPLE
	0, // BANANA
	6, // GRAPE
	1, // ORANGE
	2, // CHERRY
	3, // LEMON
	4, // WATERMELON
	7, // BLACKBERRY
	8, // STRAWBERRY
};

const Slots::Fruit Slots::WHEELS[NUM_WHEELS][NUM_SYMBOLS] = {
	{ CHERRY, LEMON, ORANGE, BANANA, CHERRY, LEMON, WATERMELON, ORANGE },
	{ BANANA, CHERRY, LEMON, ORANGE, CHERRY, WATERMELON, LEMON, ORANGE },
	{ LEMON, ORANGE, CHERRY, WATERMELON, LEMON, ORANGE, BANANA, CHERRY },
};

// notes as semitones from C0 (C4 = 48, A4 = 57), as in v0's Scale
const int Slots::SCALES[NUM_SCALES][SCALE_SIZE] = {
	{ 48, 50, 52, 53, 55, 57, 59, 60, 62, 64, 65, 67, 69, 71, 72 }, // MAJOR
	{ 48, 50, 51, 53, 55, 56, 58, 60, 62, 63, 65, 67, 68, 70, 72 }, // MINOR
	{ 48, 49, 52, 53, 55, 56, 59, 60, 61, 64, 65, 67, 68, 71, 72 }, // ARABIC
	{ 48, 50, 52, 55, 57, 60, 62, 64, 67, 69, 72 },                 // CHINESE
	{ 48, 52, 56, 60, 64, 68, 72 },                                 // SCARY
};

Slots::Wheel::Wheel(Slots &game, uint32_t size, const Fruit *symbols) {
	this->program = &game;
	this->size = size;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	this->symbols = symbols;
}

Slots::Fruit Slots::Wheel::centre() {
	int index = (int)program->round(rotation * NUM_SYMBOLS) % NUM_SYMBOLS;
	return symbols[index];
}

void Slots::Wheel::tick(float dt) {
	float previous = rotation * NUM_SYMBOLS;
	float slots = previous;

	if (speed > 0) {
		if (program->time >= spinEndTime) {
			speed -= DECELERATION * dt;
			if (speed <= 0) {
				speed = 0;
				slots = program->round(slots);
				rotation = slots / NUM_SYMBOLS;
				game->playFruit(centre());
			}
		}

		slots += speed * dt;
		while (slots >= NUM_SYMBOLS)
			slots -= NUM_SYMBOLS;
		while (slots < 0)
			slots += NUM_SYMBOLS;
		rotation = slots / NUM_SYMBOLS;
	}

	if (speed > 0 && program->floor(slots) != program->floor(previous))
		program->play(Sound::TICK);

	float slot = 2 * PI / NUM_SYMBOLS;
	float wheel = angle() * 2 * PI + slot / 2;

	for (uint32_t j = 0; j < size; j++) {
		float t = size > 1 ? (float)j / (size - 1) : 0.5f;
		float at = program->mod((t - 0.5f) * PI + wheel, 2 * PI);
		if (at < 0)
			at += 2 * PI;

		int index = (int)program->floor(at / slot) % NUM_SYMBOLS;
		float local = at - index * slot;
		Fruit fruit = symbols[index];
		float span = FRUIT_SIZE[fruit] * slot;
		bool inside = local >= (slot - span) / 2 && local <= (slot + span) / 2;

		float side = (t - 0.5f) * 2;
		pixels[j] = dim(inside ? FRUIT_COLOR[fruit] : Color::SILVER, 1 - side * side);
	}

	update();
}

Slots::Slots() {
	segmentPixels = resolution / NUM_WHEELS;
	if (segmentPixels % 2 == 0)
		segmentPixels -= 1;
	offset = (resolution - segmentPixels * NUM_WHEELS) / 2;

	for (int i = 0; i < NUM_WHEELS; i++) {
		wheels[i] = new Wheel(*this, segmentPixels, WHEELS[i]);
		wheels[i]->rotation = floor(rnd() * NUM_SYMBOLS) / NUM_SYMBOLS;
	}
}

Slots::~Slots() {
	for (int i = 0; i < NUM_WHEELS; i++)
		delete wheels[i];
}

void Slots::playFruit(Fruit fruit) {
	Bleep bleep;
	bleep.waveform = WaveformType::SAWTOOTH;
	bleep.frequency = 440.0f * pow(2.0f, (SCALES[scaleIndex][FRUIT_SCALE_POSITION[fruit]] - 57) / 12.0f);
	bleep.volume = 0.4f;
	bleep.envelope.attack = 0;
	bleep.envelope.decay = 180000;
	bleep.envelope.sustain = 0.0f;
	bleep.envelope.release = 80000;
	bleep.envelope.duration = 300000;
	play(bleep);
}

void Slots::spin() {
	for (int i = 0; i < NUM_WHEELS; i++) {
		wheels[i]->speed = MIN_SPEED + rnd() * (MAX_SPEED - MIN_SPEED);
		wheels[i]->spinEndTime = time + (uint32_t)((MIN_SPIN_DURATION + rnd() * (MAX_SPIN_DURATION - MIN_SPIN_DURATION)) * 1000000);
	}
	stage = Stage::SPINNING;
}

void Slots::evaluate() {
	if (wheels[0]->centre() == wheels[1]->centre() && wheels[1]->centre() == wheels[2]->centre())
		play(Sound::SUCCESS);

	delayTime = 4000000;
	stage = Stage::IDLE;
}

void Slots::render() {
	clear();
	for (int i = 0; i < NUM_WHEELS; i++) {
		wheels[i]->position = offset + i * segmentPixels + (segmentPixels - 1) / 2.0f;
		wheels[i]->render();
	}
}

void Slots::loop() {
	Game::loop();
	// the result stays on the strip while the delay runs
	if (delayTime > 0) {
		render();
		return;
	}

	float dt = delta / 1000000.0f;
	for (int i = 0; i < NUM_WHEELS; i++)
		wheels[i]->tick(dt);

	if (stage == Stage::SPINNING) {
		bool stopped = true;
		for (int i = 0; i < NUM_WHEELS; i++) {
			if (wheels[i]->speed != 0)
				stopped = false;
		}
		if (stopped) {
			stage = Stage::RESULT;
			evaluate();
		}
	}

	render();
}

void Slots::command(uint8_t pad, Command command) {
	switch (command) {
		case Command::LEFT_PRESS:
			scaleIndex = (scaleIndex + NUM_SCALES - 1) % NUM_SCALES;
			break;

		case Command::RIGHT_PRESS:
			scaleIndex = (scaleIndex + 1) % NUM_SCALES;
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
			if (stage == Stage::IDLE)
				spin();
			break;

		default:
			break;
	}
}
