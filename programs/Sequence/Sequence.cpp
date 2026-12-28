#include "Sequence.h"

#include "Bleep.h"
#include "Color.h"
#include "Sound.h"

const uint32_t Sequence::COLORS[4] = { Color::RED, Color::GREEN, Color::BLUE, Color::YELLOW };

// the notes of A-D in v0's scales, as semitones from C0 (C4 = 48, A4 = 57)
const int Sequence::SCALES[NUM_SCALES][4] = {
	{ 48, 50, 52, 53 }, // MAJOR
	{ 48, 50, 51, 53 }, // MINOR
	{ 48, 49, 52, 53 }, // ARABIC
	{ 48, 50, 52, 55 }, // CHINESE
	{ 48, 52, 56, 60 }, // SCARY
	{ 48, 49, 50, 51 }, // CHROMATIC
};

#define BRONZE 0xA85C32
#define SILVER 0xC0C0C0
#define GOLD 0xFFAA00

const uint32_t Sequence::RANK_SEGMENTS[TOTAL_LEVELS] = {
	BRONZE, BRONZE, BRONZE, BRONZE, BRONZE, BRONZE, BRONZE,
	SILVER, SILVER, SILVER, SILVER, SILVER, SILVER, SILVER,
	GOLD, GOLD, GOLD, GOLD, GOLD, GOLD, GOLD,
};

#define FAIL_NOTE 24 // C2
#define FAIL_DURATION 0.4f
#define TONE_RELEASE 50000

Sequence::Sequence() {
	progressBar = new ProgressBar(*this, resolution);
	progressBar->align = Align::FORWARD;
	progressBar->position = 0;
	progressBar->blend = true;
	progressBar->color = Color::BLACK;
	progressBar->onColor = Color::YELLOW;
	progressBar->offColor = Color::BLACK;
	progressBar->segments = RANK_SEGMENTS;
	progressBar->segmentCount = TOTAL_LEVELS;
	progressBar->hide(0);
}

Sequence::~Sequence() {
	delete progressBar;
}

// a note's length, faster every level
float Sequence::entryDuration() {
	return START_DURATION + (END_DURATION - START_DURATION) * (level - 1) / (TOTAL_LEVELS - 1);
}

void Sequence::playNote(int note, WaveformType waveform, float duration, uint32_t release) {
	Bleep bleep;
	bleep.waveform = waveform;
	bleep.frequency = 440.0f * pow(2.0f, (note - 57) / 12.0f);
	bleep.volume = 0.4f;
	bleep.envelope.sustain = 1.0f;
	bleep.envelope.release = release;
	bleep.envelope.duration = (uint32_t)(duration * 1000000);
	play(bleep);
}

// the whole sequence, made once at the start, never more than three of a color in a row
void Sequence::buildLevel() {
	if (level != 0)
		return;
	int runColor = -1;
	int runLength = 0;
	for (int i = 0; i < TOTAL_LEVELS; i++) {
		int color;
		do {
			color = (int)(rnd() * colors);
		} while (color == runColor && runLength >= MAX_REPEAT);
		if (color == runColor) {
			runLength++;
		} else {
			runColor = color;
			runLength = 1;
		}
		sequence[i] = color;
	}
}

// the colors in sections, dark, with one of them lit
void Sequence::display(int color) {
	int section = resolution / colors;
	for (int c = 0; c < colors; c++) {
		for (int i = c * section; i < (c + 1) * section; i++)
			pixels[i] = c == color ? COLORS[c] : darker(COLORS[c]);
	}
}

void Sequence::renderSelectEntry(int x, int w, int count, bool lit) {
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

// the start: four colors or three, the chosen one lit
void Sequence::renderSelect() {
	int unit = resolution / 7;
	int pad = (resolution - 7 * unit) / 2;
	clear();
	renderSelectEntry(pad + unit, 2 * unit, 4, selected == 0);
	renderSelectEntry(pad + 4 * unit, 2 * unit, 3, selected == 1);
}

// the progress bar shows the level, then the sequence plays
void Sequence::startLevel() {
	stage = Stage::PROGRESS;
	inputStartTime = 0;
	inputColor = -1;
	playLevel();
	progressBar->value = (float)level / TOTAL_LEVELS;
	progressBar->show(FADE / 1000000.0f);
}

void Sequence::fail() {
	playNote(FAIL_NOTE, WaveformType::SAWTOOTH, FAIL_DURATION, TONE_RELEASE);
	delayTime = 1000000;
	stage = Stage::LEVEL_FAIL;
}

void Sequence::loop() {
	Game::loop();
	if (delayTime > 0)
		return;

	if (level == 0) {
		renderSelect();
		return;
	}

	if (stage == Stage::PROGRESS) {
		if (levelTime >= 1000000)
			display(-1);
		if (progressBar->state == Fade::ON && levelTime >= PROGRESS_DURATION - FADE)
			progressBar->hide(FADE / 1000000.0f);
		progressBar->update();
		if (progressBar->state == Fade::OFF) {
			stage = Stage::PLAYBACK;
			step = 0;
			playLevel();
			display(-1);
			return;
		}
		progressBar->render();
	} else if (stage == Stage::PLAYBACK) {
		float entry = entryDuration();
		float seconds = levelTime / 1000000.0f;
		if (seconds >= level * entry) {
			display(-1);
			stage = Stage::INPUT;
			step = 1;
			inputStartTime = levelTime;
			return;
		}
		int current = (int)(seconds / entry) + 1;
		if (current != step) {
			step = current;
			int color = sequence[step - 1];
			display(color);
			playNote(SCALES[scaleIndex][color], WaveformType::SQUARE, entry * 0.9f, 0);
		}
	} else if (stage == Stage::INPUT) {
		if (levelTime - inputStartTime > INPUT_TIMEOUT)
			fail();
	} else if (stage == Stage::LEVEL_FAIL) {
		startLevel();
	}
}

void Sequence::command(uint8_t pad, Command command) {
	if (command == Command::PREV_SHORT_PRESS) {
		scaleIndex = (scaleIndex + NUM_SCALES - 1) % NUM_SCALES;
		return;
	}
	if (command == Command::NEXT_SHORT_PRESS) {
		scaleIndex = (scaleIndex + 1) % NUM_SCALES;
		return;
	}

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
				colors = selected == 0 ? 4 : 3;
				startLevel();
				break;

			default:
				break;
		}
		return;
	}

	if (stage != Stage::INPUT)
		return;

	int color;
	bool pressed;
	switch (command) {
		case Command::A_PRESS: color = 0; pressed = true; break;
		case Command::B_PRESS: color = 1; pressed = true; break;
		case Command::C_PRESS: color = 2; pressed = true; break;
		case Command::D_PRESS: color = 3; pressed = true; break;
		case Command::A_RELEASE: color = 0; pressed = false; break;
		case Command::B_RELEASE: color = 1; pressed = false; break;
		case Command::C_RELEASE: color = 2; pressed = false; break;
		case Command::D_RELEASE: color = 3; pressed = false; break;
		default: return;
	}

	if (pressed) {
		if (inputColor != -1)
			return;
		if (color != (int)sequence[step - 1]) {
			fail();
			return;
		}
		inputColor = color;
		display(color);
		playNote(SCALES[scaleIndex][color], WaveformType::SQUARE, entryDuration() * 0.9f, 0);
		return;
	}

	if (color != inputColor)
		return;
	display(-1);
	if (step < (int)level) {
		step++;
		inputColor = -1;
		return;
	}

	nextLevel();
	if ((int)level > TOTAL_LEVELS) {
		stage = Stage::COMPLETE;
		clear();
		play(Sound::SUCCESS);
		return;
	}
	if (level % LEVELS_PER_RANK == 1)
		play(Sound::SUCCESS);
	startLevel();
}
