#include "MemoryMatch.h"

#include "Color.h"
#include "Sound.h"

const uint32_t MemoryMatch::CARD_COLORS[MAX_PAIRS] = {
	Color::RED, Color::GREEN, Color::BLUE, Color::YELLOW,
	Color::MAGENTA, Color::CYAN, Color::ORANGE, Color::PURPLE,
};

MemoryMatch::MemoryMatch() {
	playLevel();
}

// the pairs shuffled face down, laid out across the strip with a gap between cards
void MemoryMatch::buildLevel() {
	if (level == 0)
		return;

	pairCount = BASE_PAIRS + (int)level - 1;
	if (pairCount > MAX_PAIRS)
		pairCount = MAX_PAIRS;
	slotCount = 2 * pairCount;

	for (int i = 0; i < slotCount; i++) {
		cards[i].color = CARD_COLORS[i / 2];
		cards[i].revealed = false;
		cards[i].matched = false;
	}
	for (int i = slotCount - 1; i > 0; i--) {
		int j = (int)(rnd() * (i + 1));
		uint32_t color = cards[i].color;
		cards[i].color = cards[j].color;
		cards[j].color = color;
	}

	int gaps = slotCount - 1;
	cardWidth = ((int)resolution - gaps) / slotCount;
	boardOffset = ((int)resolution - (slotCount * cardWidth + gaps)) / 2;
	cursor = 0;
	firstPick = -1;
	stage = Stage::PLAYING;
}

int MemoryMatch::slotStart(int slot) {
	return boardOffset + slot * (cardWidth + 1);
}

void MemoryMatch::flip() {
	Card &card = cards[cursor];
	if (card.matched || card.revealed)
		return;
	card.revealed = true;

	if (firstPick < 0) {
		firstPick = cursor;
		play(Sound::TICK);
		return;
	}

	Card &first = cards[firstPick];
	if (first.color == card.color) {
		first.matched = true;
		card.matched = true;
		score++;
		play(Sound::EXPLOSION);
		firstPick = -1;

		for (int i = 0; i < slotCount; i++) {
			if (!cards[i].matched)
				return;
		}
		play(Sound::SUCCESS);
		if (pairCount >= MAX_PAIRS) {
			stage = Stage::GAME_COMPLETE;
		} else {
			stage = Stage::ROUND_COMPLETE;
			delayTime = RESULT_FLASH;
		}
	} else {
		play(Sound::WARNING);
		mismatchA = firstPick;
		mismatchB = cursor;
		mismatchTime = time;
		firstPick = -1;
		stage = Stage::MISMATCH;
	}
}

void MemoryMatch::render() {
	clear();
	for (int slot = 0; slot < slotCount; slot++) {
		Card &card = cards[slot];
		uint32_t color = card.matched || card.revealed ? card.color : Color::GRAY;
		int start = slotStart(slot);
		for (int i = start < 0 ? 0 : start; i < start + cardWidth && i < (int)resolution; i++)
			pixels[i] = color;
	}

	float centre = slotStart(cursor) + cardWidth / 2.0f;
	int width = cardWidth / 4 > 1 ? cardWidth / 4 : 1;
	int start = (int)floor(centre - width / 2.0f);
	for (int i = start < 0 ? 0 : start; i < start + width && i < (int)resolution; i++)
		pixels[i] = Color::WHITE;
}

void MemoryMatch::loop() {
	Game::loop();

	if (stage == Stage::MISMATCH) {
		if (time - mismatchTime >= MISMATCH_SHOW_TIME) {
			cards[mismatchA].revealed = false;
			cards[mismatchB].revealed = false;
			stage = Stage::PLAYING;
		}
	} else if (stage == Stage::ROUND_COMPLETE) {
		if (delayTime == 0)
			nextLevel();
	}

	render();
}

void MemoryMatch::command(uint8_t pad, Command command) {
	if (stage != Stage::PLAYING)
		return;

	if (command == Command::LEFT_PRESS) {
		if (cursor > 0)
			cursor--;
	} else if (command == Command::RIGHT_PRESS) {
		if (cursor < slotCount - 1)
			cursor++;
	} else if (command == Command::FIRE_PRESS) {
		flip();
	}
}
