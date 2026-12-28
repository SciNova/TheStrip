#include "Race.h"

#include "Bleep.h"
#include "Color.h"
#include "Sound.h"

Race::Semaphore::Semaphore(Race &game, uint32_t size) {
	this->program = &game;
	this->size = size;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	blend = true;
	state = Fade::OFF;
	alpha = 0.0f;
}

void Race::Semaphore::beep(uint32_t duration) {
	Bleep bleep;
	bleep.waveform = WaveformType::SQUARE;
	bleep.frequency = 880.0f;
	bleep.volume = 0.4f;
	bleep.envelope.sustain = 1.0f;
	bleep.envelope.release = 50000;
	bleep.envelope.duration = duration;
	game->play(bleep);
}

void Race::Semaphore::update() {
	Sprite::update();

	if (state == Fade::ON) {
		if (!on) {
			on = true;
			onTime = game->time;
		}
		float elapsed = (game->time - onTime) / 1000000.0f;
		if (phase == Phase::NONE && elapsed >= 1.0f) {
			phase = Phase::RED;
			beep(150000);
		} else if (phase == Phase::RED && elapsed >= 2.0f) {
			phase = Phase::RED2;
			beep(150000);
		} else if (phase == Phase::RED2 && elapsed >= 3.0f) {
			phase = Phase::YELLOW;
			beep(150000);
		} else if (phase == Phase::YELLOW && elapsed >= 4.0f) {
			phase = Phase::GREEN;
			beep(400000);
		} else if (phase == Phase::GREEN && elapsed >= 5.5f) {
			hide();
		}
	}

	bool red = phase != Phase::NONE;
	bool red2 = phase == Phase::RED2 || phase == Phase::YELLOW || phase == Phase::GREEN;
	bool yellow = phase == Phase::YELLOW || phase == Phase::GREEN;
	bool green = phase == Phase::GREEN;
	uint32_t colors[4] = {
		green ? Color::GREEN : game->darker(Color::GREEN),
		yellow ? Color::YELLOW : game->darker(Color::YELLOW),
		red2 ? Color::RED : game->darker(Color::RED),
		red ? Color::RED : game->darker(Color::RED),
	};

	int light = ((int)size - 3) / 4;
	for (uint32_t i = 0; i < size; i++) {
		pixels[i] = Color::BLACK;
		for (int l = 0; l < 4; l++) {
			int start = l * (light + 1);
			if ((int)i >= start && (int)i < start + light)
				pixels[i] = colors[l];
		}
	}
}

Race::Result::Result(Race &game, float hostTravel, float guestTravel) {
	this->program = &game;
	this->size = game.resolution;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	this->hostTravel = hostTravel;
	this->guestTravel = guestTravel;
	blend = true;
	align = Align::FORWARD;
	position = 0;
	state = Fade::OFF;
	alpha = 0.0f;
}

void Race::Result::update() {
	Sprite::update();

	float elapsed = 0.0f;
	if (state == Fade::ON) {
		if (!on) {
			on = true;
			onTime = game->time;
		}
		elapsed = (game->time - onTime) / 1000000.0f;
		if (elapsed >= HELD)
			hide(1.0f);
	}

	int third = (int)size / 3;
	int start = ((int)size - third) / 2;
	int end = start + third;
	int half = start + third / 2;
	bool bright = (int)program->floor(elapsed / FLASH_PERIOD) % 2 == 0;
	float target = TOTAL_LAPS * 2.0f * game->resolution;

	for (int i = 0; i < (int)size; i++) {
		if (i < start || i >= end)
			pixels[i] = Color::BLACK;
		else if (i < half)
			pixels[i] = hostTravel >= target && bright ? Color::MAGENTA : game->darker(Color::MAGENTA);
		else
			pixels[i] = guestTravel >= target && bright ? Color::ROYAL_BLUE : game->darker(Color::ROYAL_BLUE);
	}
}

Race::Player::Player(Race &game, uint32_t color, uint32_t trailLength, uint32_t playerPixels) {
	this->program = &game;
	this->size = trailLength + playerPixels;
	pixels = new uint32_t[this->size];
	clear();
	this->game = &game;
	this->color = color;
	this->trailLength = trailLength;
	this->playerPixels = playerPixels;
	location = game.resolution / 2.0f;
	boostSpeed = 0.5f * game.resolution;
	maxSpeed = 1.5f * game.resolution;
	align = Align::BACKWARD;
	edge = Edge::MIRROR;
}

void Race::Player::tick(float dt) {
	int resolution = game->resolution;
	float oldLocation = location;
	speed *= game->max(0.0f, 1.0f - friction * dt);
	location += speed * (reverse ? -1 : 1) * dt;
	if (location < 0) {
		location = -location;
		reverse = !reverse;
	} else if (location >= resolution) {
		location = 2 * (resolution - 1) - location;
		reverse = !reverse;
	}

	float previousTravel = travel;
	travel += game->abs(location - oldLocation);
	if (travel >= lap * resolution * 2.0f) {
		lap++;
		game->play(Sound::CHECKPOINT);
	}

	int previousTick = (int)game->floor(previousTravel / (resolution * TICK));
	int currentTick = (int)game->floor(travel / (resolution * TICK));
	if (previousTick != currentTick)
		game->play(Sound::TICK);

	align = reverse ? Align::FORWARD : Align::BACKWARD;
	position = location;

	trailSpeed *= game->max(0.0f, 1.0f - trailFriction * dt);
	float fraction = game->min(trailSpeed / boostSpeed, 1.0f);
	uint32_t trailPixels = 1 + (uint32_t)game->floor(fraction * (trailLength - 1));

	int head = reverse ? 0 : size - 1;
	int step = reverse ? 1 : -1;
	for (uint32_t d = 0; d < size; d++) {
		int index = head + (int)d * step;
		if (d < playerPixels) {
			pixels[index] = color;
		} else if (d < playerPixels + trailPixels) {
			float t = d - playerPixels;
			float brightness = trailPixels == 1 ? 1.0f : 1.0f - (128.0f / 255.0f) * (t / (trailPixels - 1));
			pixels[index] = dim(color, brightness);
		} else {
			pixels[index] = TRANSPARENT;
		}
	}
}

void Race::Player::boost() {
	speed += boostSpeed;
	if (speed > maxSpeed)
		speed = maxSpeed;
	trailSpeed = speed;
}

Race::Race() {
	buildRace();
	stage = Stage::COUNTDOWN;
	semaphore->show();
}

Race::~Race() {
	deleteRace();
	delete result;
}

void Race::deleteRace() {
	delete playerA;
	delete playerB;
	delete semaphore;
	delete progressBarA;
	delete progressBarB;
}

// the two cars at the start, the lights at the far end, a progress bar for each player
void Race::buildRace() {
	deleteRace();

	float cluster = (inverted ? 7.0f / 8.0f : 1.0f / 8.0f) * resolution;
	float offset = START_OFFSET * resolution;
	float centre = resolution / 2.0f;
	uint32_t trailLength = (uint32_t)round(resolution * Player::TRAIL);
	uint32_t playerPixels = (uint32_t)max(1.0f, floor(resolution * Player::PLAYER_SIZE));

	playerA = new Player(*this, Color::MAGENTA, trailLength, playerPixels);
	playerA->location = cluster + offset;
	playerA->travel = -abs(playerA->location - centre);
	playerB = new Player(*this, Color::ROYAL_BLUE, trailLength, playerPixels);
	playerB->location = cluster - offset;
	playerB->travel = -abs(playerB->location - centre);

	semaphore = new Semaphore(*this, resolution / 4);
	if (inverted) {
		semaphore->align = Align::FORWARD;
		semaphore->position = 0;
	} else {
		semaphore->align = Align::BACKWARD;
		semaphore->position = resolution - 1;
		semaphore->inverted = true;
	}

	uint32_t half = resolution / 2;
	progressBarA = new ProgressBar(*this, half);
	progressBarA->align = Align::FORWARD;
	progressBarA->position = 0;
	progressBarB = new ProgressBar(*this, half);
	progressBarB->align = Align::BACKWARD;
	progressBarB->position = resolution - 1;
	progressBarB->inverted = true;
	progressBarA->color = Color::BLACK;
	progressBarA->onColor = BAR_COLOR;
	progressBarA->offColor = Color::BLACK;
	progressBarB->color = Color::BLACK;
	progressBarB->onColor = BAR_COLOR;
	progressBarB->offColor = Color::BLACK;
}

void Race::drawTrack() {
	progressBarA->update();
	progressBarB->update();
	progressBarA->render();
	progressBarB->render();

	int left = resolution / 2 - 1;
	int right = resolution / 2;
	if (left >= 0)
		pixels[left] = BAR_COLOR;
	if (right < (int)resolution)
		pixels[right] = BAR_COLOR;
}

void Race::loop() {
	Game::loop();

	float target = TOTAL_LAPS * 2.0f * resolution;

	if (stage == Stage::COUNTDOWN || stage == Stage::PLAYING) {
		if (delayTime > 0)
			return;

		float dt = delta / 1000000.0f;
		playerA->tick(dt);
		playerB->tick(dt);
		progressBarA->value = playerA->travel / target;
		progressBarB->value = playerB->travel / target;

		clear();
		drawTrack();
		playerA->render();
		playerB->render();

		if (semaphore->state != Fade::OFF) {
			semaphore->update();
			semaphore->render();
		}

		if (stage == Stage::COUNTDOWN) {
			if (semaphore->state == Fade::ON && semaphore->phase == Semaphore::Phase::GREEN)
				stage = Stage::PLAYING;
		} else if (playerA->lap > TOTAL_LAPS || playerB->lap > TOTAL_LAPS) {
			play(Sound::SUCCESS);
			float hostTravel = playerA->travel;
			float guestTravel = playerB->travel;
			inverted = !inverted;
			buildRace();
			delete result;
			result = new Result(*this, hostTravel, guestTravel);
			result->show(1.0f);
			stage = Stage::RESULT;
		}
	} else if (stage == Stage::RESULT) {
		if (result->state == Fade::OFF) {
			stage = Stage::COUNTDOWN;
			semaphore->show();
		} else {
			clear();
			drawTrack();
			playerA->render();
			playerB->render();
			result->update();
			result->render();
		}
	}
}

void Race::command(uint8_t pad, Command command) {
	if (stage != Stage::PLAYING)
		return;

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
			if (pad == 0)
				playerA->boost();
			else if (pad == 1)
				playerB->boost();
			break;

		default:
			break;
	}
}
