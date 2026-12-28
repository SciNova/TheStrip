#ifndef MEMORY_MATCH_H
#define MEMORY_MATCH_H

#include "Game.h"
#include "Command.h"

// Face-down cards in pairs of colors: LEFT and RIGHT move the cursor, FIRE turns a card.
// Every level has one more pair, up to eight.
class MemoryMatch : public Game {
private:
	enum class Stage {
		PLAYING,
		MISMATCH,
		ROUND_COMPLETE,
		GAME_COMPLETE,
	};

	struct Card {
		uint32_t color;
		bool revealed;
		bool matched;
	};

	static constexpr int BASE_PAIRS = 3;
	static constexpr int MAX_PAIRS = 8;
	static constexpr uint32_t MISMATCH_SHOW_TIME = 800000;
	static constexpr uint32_t RESULT_FLASH = 1500000;

	static const uint32_t CARD_COLORS[MAX_PAIRS];

	Card cards[2 * MAX_PAIRS];
	int pairCount = 0;
	int slotCount = 0;
	int cardWidth = 0;
	int boardOffset = 0;
	int cursor = 0;
	int firstPick = -1;
	int mismatchA = 0;
	int mismatchB = 0;
	uint32_t mismatchTime = 0;
	int score = 0;
	Stage stage = Stage::PLAYING;

	void flip();
	int slotStart(int slot);
	void render();

public:
	MemoryMatch();
	void buildLevel();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
