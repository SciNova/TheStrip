#ifndef RACE_H
#define RACE_H

#include "Game.h"
#include "Command.h"
#include "Sprite.h"
#include "ProgressBar.h"

// Two players race back and forth along the strip; whoever does the laps first wins.
// It has no levels: after each result the race starts again from the other side.
class Race : public Game {
private:
	enum class Stage {
		COUNTDOWN,
		PLAYING,
		RESULT,
	};

	static constexpr int TOTAL_LAPS = 10;
	static constexpr float START_OFFSET = 1.0f / 40.0f;
	static constexpr uint32_t BAR_COLOR = 0x3C3C00;

	// the starting lights: red, red, yellow, green, one second apart
	class Semaphore : public Sprite {
	public:
		enum class Phase {
			NONE,
			RED,
			RED2,
			YELLOW,
			GREEN,
		};

		Phase phase = Phase::NONE;

		Semaphore(Race &game, uint32_t size);
		void update();

	private:
		Race *game;
		bool on = false;
		uint32_t onTime = 0;
		void beep(uint32_t duration);
	};

	// who won: the winner's half flashing, the other one dark
	class Result : public Sprite {
	public:
		Result(Race &game, float hostTravel, float guestTravel);
		void update();

	private:
		static constexpr float HELD = 3.6f;
		static constexpr float FLASH_PERIOD = 0.15f;

		Race *game;
		float hostTravel;
		float guestTravel;
		bool on = false;
		uint32_t onTime = 0;
	};

	// a car with a trail that grows with its speed, bouncing between the ends of the strip
	class Player : public Sprite {
	public:
		static constexpr float TRAIL = 1.0f / 8.0f;
		static constexpr float TICK = 1.0f / 12.0f;
		static constexpr float PLAYER_SIZE = 4.0f / 120.0f;

		uint32_t color;
		float location;
		float speed = 0.0f;
		float trailSpeed = 0.0f;
		bool reverse = false;
		float travel = 0.0f;
		int lap = 0;

		Player(Race &game, uint32_t color, uint32_t trailLength, uint32_t playerPixels);
		void tick(float dt);
		void boost();

	private:
		Race *game;
		uint32_t trailLength;
		uint32_t playerPixels;
		float boostSpeed;
		float maxSpeed;
		float friction = 3.75f;
		float trailFriction = 2.5f;
	};

	Player *playerA = nullptr;
	Player *playerB = nullptr;
	Semaphore *semaphore = nullptr;
	ProgressBar *progressBarA = nullptr;
	ProgressBar *progressBarB = nullptr;
	Result *result = nullptr;
	Stage stage = Stage::COUNTDOWN;
	bool inverted = false;

	void buildRace();
	void deleteRace();
	void drawTrack();

public:
	Race();
	~Race();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
