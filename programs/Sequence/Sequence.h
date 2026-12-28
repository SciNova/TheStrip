#ifndef SEQUENCE_H
#define SEQUENCE_H

#include "Game.h"
#include "Command.h"
#include "ProgressBar.h"
#include "Bleep.h"

// A sequence of colors and tones, one longer every level; repeat it with A-D.
// The start chooses four colors or three; 21 levels, in bronze, silver and gold.
class Sequence : public Game {
private:
	enum class Stage {
		PROGRESS,
		PLAYBACK,
		INPUT,
		LEVEL_FAIL,
		COMPLETE,
	};

	static constexpr int TOTAL_LEVELS = 21;
	static constexpr int LEVELS_PER_RANK = 7;
	static constexpr int MAX_REPEAT = 3;
	static constexpr int NUM_SCALES = 6;
	static constexpr float START_DURATION = 0.4f;
	static constexpr float END_DURATION = 0.15f;
	static constexpr uint32_t INPUT_TIMEOUT = 5000000;
	static constexpr uint32_t PROGRESS_DURATION = 3000000;
	static constexpr uint32_t FADE = 1000000;

	static const uint32_t COLORS[4];
	static const int SCALES[NUM_SCALES][4];
	static const uint32_t RANK_SEGMENTS[TOTAL_LEVELS];

	ProgressBar *progressBar;
	uint32_t sequence[TOTAL_LEVELS];
	Stage stage = Stage::PROGRESS;
	int step = 1;
	uint32_t inputStartTime = 0;
	int inputColor = -1;
	int scaleIndex = 0;
	int colors = 4;
	int selected = 0;

	float entryDuration();
	void playNote(int note, WaveformType waveform, float duration, uint32_t release);
	void display(int color);
	void renderSelect();
	void renderSelectEntry(int x, int w, int count, bool lit);
	void startLevel();
	void fail();

public:
	Sequence();
	~Sequence();
	void buildLevel();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
