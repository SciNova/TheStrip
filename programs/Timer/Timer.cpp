#include "Timer.h"

#include "Bleep.h"
#include "Color.h"

#define W Color::WHITE
#define o Color::BLACK

// zero to nine, a row of 21 pixels each, the dots black (o)
const uint32_t Timer::DIGITS[DIGIT_COUNT * FACE_SIZE] = {
	W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W, W,
	W, W, W, W, W, W, W, W, W, W, o, W, W, W, W, W, W, W, W, W, W,
	W, W, W, W, o, W, W, W, W, W, W, W, W, W, W, W, o, W, W, W, W,
	W, W, W, W, o, W, W, W, W, W, o, W, W, W, W, W, o, W, W, W, W,
	W, W, W, o, W, o, W, W, W, W, W, W, W, W, W, o, W, o, W, W, W,
	W, W, W, o, W, o, W, W, W, W, o, W, W, W, W, o, W, o, W, W, W,
	W, o, W, o, W, o, W, W, W, W, W, W, W, W, o, W, o, W, o, W, W,
	W, o, W, o, W, o, W, W, W, W, o, W, W, W, o, W, o, W, o, W, W,
	W, o, W, o, W, o, W, o, W, W, W, W, W, o, W, o, W, o, W, o, W,
	W, o, W, o, W, o, W, o, W, W, o, W, W, o, W, o, W, o, W, o, W,
};

#undef W
#undef o

Timer::Timer() {
	// both when the bar still gets half a face; the digits alone when two faces fit
	digitsAndBar = resolution >= 4 * MARGIN + 2 * FACE_SIZE + FACE_SIZE / 2.0f;
	digitsWhileSetting = !digitsAndBar && resolution >= 3 * MARGIN + 2 * FACE_SIZE;

	for (int i = 0; i < 2; i++) {
		cubes[i] = new RotatingCube(*this, DIGITS, FACE_SIZE, DIGIT_COUNT);
		cubes[i]->position = (i + 1) * MARGIN + i * FACE_SIZE + (FACE_SIZE - 1) / 2.0f;
	}

	// the rest of the strip after the cubes, or all of it, within the margins; odd, like every sprite
	int barStart = digitsAndBar ? 3 * MARGIN + 2 * FACE_SIZE : MARGIN;
	int barSize = (int)resolution - MARGIN - barStart;
	if (barSize < 1)
		barSize = 1;
	if (barSize % 2 == 0)
		barSize -= 1;

	progressBar = new ProgressBar(*this, barSize);
	progressBar->align = Align::FORWARD;
	progressBar->position = barStart;
	progressBar->color = Color::DARK_BLUE;
	progressBar->onColor = Color::CYAN;
	progressBar->offColor = Color::DARK_BLUE;
}

Timer::~Timer() {
	for (int i = 0; i < 2; i++)
		delete cubes[i];
	delete progressBar;
}

void Timer::armFromTotalMinutes() {
	totalSeconds = totalMinutes * 60;
	remainingSeconds = totalSeconds;
}

void Timer::adjustMinutes(int minutes) {
	totalMinutes += minutes;
	if (totalMinutes < 0)
		totalMinutes = 0;
	if (totalMinutes > MAX_MINUTES)
		totalMinutes = MAX_MINUTES;
	if (state == State::PAUSED)
		armFromTotalMinutes();
}

void Timer::loop() {
	float dt = delta / 1000000.0f;

	if (state == State::RUNNING) {
		remainingSeconds -= dt;
		if (remainingSeconds <= 0) {
			remainingSeconds = 0;
			state = State::ALARM;
			alarmTime = 0;
			alarmBeepsPlayed = 0;
		}
	} else if (state == State::ALARM) {
		alarmTime += dt;
		float beepSlot = ALARM_BEEP_DURATION + ALARM_BEEP_GAP;
		if (alarmBeepsPlayed < ALARM_BEEP_COUNT && alarmTime >= alarmBeepsPlayed * beepSlot) {
			Bleep bleep;
			bleep.waveform = WaveformType::SQUARE;
			bleep.frequency = ALARM_BEEP_FREQUENCY;
			bleep.volume = 0.4f;
			bleep.envelope.attack = 0;
			bleep.envelope.decay = 0;
			bleep.envelope.sustain = 1.0f;
			bleep.envelope.release = 20000;
			bleep.envelope.duration = (uint32_t)(ALARM_BEEP_DURATION * 1000000);
			play(bleep);
			alarmBeepsPlayed++;
		}
		if (alarmBeepsPlayed >= ALARM_BEEP_COUNT && alarmTime >= ALARM_BEEP_COUNT * beepSlot)
			state = State::SETUP;
	}

	for (uint32_t i = 0; i < resolution; i++)
		pixels[i] = Color::DARK_BLUE;

	bool setting = state == State::SETUP || state == State::PAUSED;
	bool showDigits = digitsAndBar || (digitsWhileSetting && setting);
	bool showBar = digitsAndBar || !showDigits;

	if (showDigits) {
		bool live = state == State::RUNNING || state == State::PAUSED;
		int minutes = live ? (int)ceil(remainingSeconds / 60) : totalMinutes;
		cubes[0]->rotation = (minutes / 10) / (float)DIGIT_COUNT;
		cubes[1]->rotation = (minutes % 10) / (float)DIGIT_COUNT;
		for (int i = 0; i < 2; i++) {
			cubes[i]->update();
			cubes[i]->render();
		}
	}

	if (showBar) {
		if (state == State::SETUP)
			progressBar->value = 1.0f;
		else if (state == State::ALARM)
			progressBar->value = 0.0f;
		else
			progressBar->value = totalSeconds > 0 ? remainingSeconds / totalSeconds : 0.0f;
		progressBar->update();
		progressBar->render();
	}
}

void Timer::command(uint8_t pad, Command command) {
	bool setting = state == State::SETUP || state == State::PAUSED;

	switch (command) {
		case Command::LEFT_PRESS:
			if (setting)
				adjustMinutes(-1);
			break;

		case Command::RIGHT_PRESS:
			if (setting)
				adjustMinutes(1);
			break;

		case Command::UP_PRESS:
			if (setting)
				adjustMinutes(10);
			break;

		case Command::DOWN_PRESS:
			if (setting)
				adjustMinutes(-10);
			break;

		case Command::FIRE_PRESS:
		case Command::FIRE2_PRESS:
			if (state == State::SETUP) {
				if (totalMinutes > 0) {
					armFromTotalMinutes();
					state = State::RUNNING;
				}
			} else if (state == State::RUNNING) {
				state = State::PAUSED;
			} else if (state == State::PAUSED) {
				state = State::RUNNING;
			}
			break;

		default:
			break;
	}
}
