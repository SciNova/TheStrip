#ifndef SHOOTERS_H
#define SHOOTERS_H

#include "Game.h"
#include "Command.h"

class Shooters : public Game {
private:
	class Spark {
	public:
		float location = 0.0f;
		float velocity = 0.0f;

		void update(Shooters &game, float gravity);
	};

	class Shot {
	private:
		static constexpr uint32_t SHOT_DURATION = 300000; // microseconds
		static constexpr uint32_t SPARK_DURATION = 800000; // microseconds
		static constexpr int SPARK_COUNT = 10;
		static constexpr float RADIUS = 1.0f / 5;

		float location = 0.0f;
		uint32_t timestamp = 0;
		Spark sparks[SPARK_COUNT];

		void explode(Shooters &game);

	public:
		enum class State {
			SHOT,
			HIT,
			DONE,
		};

		State state = State::DONE;

		Shot() = default;
		Shot(Shooters &game, float location);

		void update(Shooters &game);
		void render(Shooters &game);
	};

	class Target {
	protected:
		static constexpr uint32_t FADE_DURATION = 1000000; // microseconds

		void span(int &start, int &end);
		void put(Shooters &game, int i, uint32_t color);

	public:
		enum class TargetState {
			ACTIVE,
			HIT,
			GONE,
		};

		float location;
		uint32_t color;
		float size;
		TargetState state = TargetState::ACTIVE;
		float visibility = 0.0f;
		int fadeDirection = 0;
		uint32_t fadeStartTime = 0;

		Target(float location, uint32_t color, float size);

		void hit();
		void show(Shooters &game);
		void hide(Shooters &game);
		virtual void update(Shooters &game);
		virtual void render(Shooters &game);
	};

	class Duck : public Target {
	private:
		static constexpr float SPEED_MIN = 0.05f;
		static constexpr float SPEED_MAX = 0.15f;

		float speed;

	public:
		Duck(Shooters &game, float location, int direction = 1);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Crow : public Target {
	private:
		enum class State {
			RESTING,
			FLYING,
		};

		static constexpr float REST_MIN = 0.4f;
		static constexpr float REST_MAX = 1.5f;
		static constexpr float DISTANCE_MIN = 0.1f;
		static constexpr float DISTANCE_MAX = 0.5f;
		static constexpr float SPEED_MIN = 0.2f;
		static constexpr float SPEED_MAX = 0.5f;
		static constexpr float WING_RATE = 0.3f;

		State actionState = State::RESTING;
		uint32_t timestamp;
		uint32_t patience;
		float moveStart;
		float moveEnd;
		float speed = 0.0f;

	public:
		Crow(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Cat : public Target {
	private:
		enum class State {
			RESTING,
			MOVING,
		};

		static constexpr float REST_MIN = 0.5f;
		static constexpr float REST_MAX = 2.5f;
		static constexpr float DISTANCE_MIN = 0.05f;
		static constexpr float DISTANCE_MAX = 0.4f;
		static constexpr float SPEED_MIN = 0.1f;
		static constexpr float SPEED_MAX = 0.3f;

		State actionState = State::RESTING;
		uint32_t timestamp;
		uint32_t patience;
		float moveStart;
		float moveEnd;
		float speed = 0.0f;

	public:
		Cat(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Rat : public Target {
	private:
		enum class State {
			RESTING,
			MOVING,
		};

		static constexpr float REST_MIN = 0.2f;
		static constexpr float REST_MAX = 0.8f;
		static constexpr float DISTANCE_MIN = 0.1f;
		static constexpr float DISTANCE_MAX = 0.6f;
		static constexpr float SPEED_MIN = 0.4f;
		static constexpr float SPEED_MAX = 0.8f;

		State actionState = State::RESTING;
		uint32_t timestamp;
		uint32_t patience;
		float moveStart;
		float moveEnd;
		float speed = 0.0f;

	public:
		Rat(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Pot : public Target {
	private:
		static constexpr float SPEED_MIN = 0.1f;
		static constexpr float SPEED_MAX = 0.25f;

		float speed;

	public:
		Pot(Shooters &game, float location, int direction = 1);

		void update(Shooters &game) override;
	};

	class Fly : public Target {
	private:
		static constexpr float ACCEL = 0.6f;
		static constexpr float MAX_SPEED = 0.25f;

		float speed = 0.0f;

	public:
		Fly(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Monkey : public Target {
	private:
		enum class State {
			RESTING,
			MOVING,
		};

		static constexpr float REST_MIN = 0.1f;
		static constexpr float REST_MAX = 0.5f;
		static constexpr float DISTANCE_MIN = 0.1f;
		static constexpr float DISTANCE_MAX = 0.4f;
		static constexpr float SPEED_MIN = 0.3f;
		static constexpr float SPEED_MAX = 0.5f;

		State actionState = State::RESTING;
		uint32_t timestamp;
		uint32_t patience;
		float moveStart;
		float moveEnd;
		float speed = 0.0f;

	public:
		Monkey(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Frog : public Target {
	private:
		enum class State {
			RESTING,
			JUMPING,
		};

		static constexpr float REST_MIN = 0.5f;
		static constexpr float REST_MAX = 2.0f;
		static constexpr float JUMP_DISTANCE_MIN = 0.1f;
		static constexpr float JUMP_DISTANCE_MAX = 0.2f;
		static constexpr uint32_t JUMP_DURATION = 250000; // microseconds

		State actionState = State::RESTING;
		uint32_t timestamp;
		uint32_t patience;
		float jumpStart;
		float jumpEnd;

	public:
		Frog(Shooters &game, float location);

		void update(Shooters &game) override;
		void render(Shooters &game) override;
	};

	class Balloon : public Target {
	private:
		static constexpr float ACCEL = 0.3f;
		static constexpr float MAX_SPEED = 0.15f;

		float velocity = 0.0f;

	public:
		Balloon(Shooters &game, float location);

		void update(Shooters &game) override;
	};

	class Obstacle {
	public:
		float location = 0.0f;
		uint32_t color = 0;
		float size = 0.0f;
	};

	class Player {
	private:
		static constexpr float SPEED = 0.7f;
		static constexpr int SHOT_COUNT = 20;

		Shot shots[SHOT_COUNT];

	public:
		enum class State {
			IDLE,
			AIM_LEFT,
			AIM_RIGHT,
		};

		State state = State::IDLE;
		float location;

		Player(Shooters &game);

		void shoot(Shooters &game);
		void update(Shooters &game);
		void render(Shooters &game);
	};

	static constexpr int TARGET_COUNT = 1;

	Player player;
	Frog frog;
	Target *targets[TARGET_COUNT];

	float randomRange(float min, float max);
	float easeOut(float t);
	void blendMax(int index, uint32_t color);
	uint32_t scaleColor(uint32_t color, float factor);
	void playCroak(int index);

public:
	Shooters();

	void loop();
	void command(uint8_t pad, Command command);
};

#endif
