#ifndef SLOTS_H
#define SLOTS_H

#include "Game.h"
#include "Command.h"
#include "RotatingSprite.h"

class Slots : public Game {
private:
	enum Fruit {
		APPLE,
		BANANA,
		GRAPE,
		ORANGE,
		CHERRY,
		LEMON,
		WATERMELON,
		BLACKBERRY,
		STRAWBERRY,
	};

	enum class Stage {
		IDLE,
		SPINNING,
		RESULT,
	};

	static constexpr int NUM_WHEELS = 3;
	static constexpr int NUM_SYMBOLS = 8;
	static constexpr int NUM_SCALES = 5;
	static constexpr int SCALE_SIZE = 15;
	static constexpr float DECELERATION = 15.0f;
	static constexpr float MIN_SPEED = 10.0f;
	static constexpr float MAX_SPEED = 40.0f;
	static constexpr float MIN_SPIN_DURATION = 2.0f;
	static constexpr float MAX_SPIN_DURATION = 5.0f;

	static const float FRUIT_SIZE[];
	static const uint32_t FRUIT_COLOR[];
	static const int FRUIT_SCALE_POSITION[];
	static const Fruit WHEELS[NUM_WHEELS][NUM_SYMBOLS];
	static const int SCALES[NUM_SCALES][SCALE_SIZE];

	// a reel: rotation is in turns, a whole number of eighths puts a fruit in the middle
	class Wheel : public RotatingSprite {
	public:
		float speed = 0.0f;
		uint32_t spinEndTime = 0;

		Wheel(Slots &game, uint32_t size, const Fruit *symbols);
		void tick(float dt);
		Fruit centre();

	private:
		Slots *game;
		const Fruit *symbols;
	};

	Wheel *wheels[NUM_WHEELS];
	Stage stage = Stage::IDLE;
	int scaleIndex = 0;
	int segmentPixels = 0;
	int offset = 0;

	void spin();
	void evaluate();
	void render();
	void playFruit(Fruit fruit);

public:
	Slots();
	~Slots();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
