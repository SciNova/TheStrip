#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

#include "Program.h"
#include "Command.h"
#include "RotatingCube.h"
#include "ProgressBar.h"

class Timer : public Program {
private:
	static constexpr int DIGIT_COUNT = 10;
	static constexpr int FACE_SIZE = 21;
	// at both ends, between the cubes, and between the cubes and the bar
	static constexpr int MARGIN = 3;
	static constexpr int MAX_MINUTES = 99;
	static constexpr int ALARM_BEEP_COUNT = 3;
	static constexpr float ALARM_BEEP_DURATION = 0.15f;
	static constexpr float ALARM_BEEP_GAP = 0.15f;
	static constexpr float ALARM_BEEP_FREQUENCY = 1800.0f;

	static const uint32_t DIGITS[DIGIT_COUNT * FACE_SIZE];

	enum class State {
		SETUP,
		RUNNING,
		PAUSED,
		ALARM,
	};

	// the tens and the ones; a whole number of tenths of a turn puts a digit in front
	RotatingCube *cubes[2];
	ProgressBar *progressBar;
	// digits and bar together, or digits only while setting and the bar while running, or the bar only
	bool digitsAndBar = false;
	bool digitsWhileSetting = false;

	State state = State::SETUP;
	int totalMinutes = 0;
	float totalSeconds = 0;
	float remainingSeconds = 0;
	float alarmTime = 0;
	int alarmBeepsPlayed = 0;

	void armFromTotalMinutes();
	void adjustMinutes(int minutes);

public:
	Timer();
	~Timer();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
