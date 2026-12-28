#ifndef GOLF_H
#define GOLF_H

#include "Game.h"
#include "Command.h"

class Golf : public Game {
private:
	class Hole {
	public:
		float location = 0.0f;
		float radius = 0.0f;

		bool contains(float location);
		void render(Golf &game);
	};

	class Obstacle {
	public:
		enum class Type {
			SAND,
			LAKE,
			CONCRETE,
		};

		Type type = Type::SAND;
		float location = 0.0f;
		float size = 0.0f;

		bool contains(float location);
		float speedFactor();
		void render(Golf &game);
	};

	class Ball {
	public:
		static constexpr float GRAVITY = 10.0f;
		static constexpr float DRAG = 1.5f;
		static constexpr float HEIGHT_MARGIN = 1.2f;
		static constexpr float MAX_SHADOW = 30.0f;

		float location = 0.0f;
		float height = 0.0f;
		float apex = 0.0f;
		float vx = 0.0f;
		float vy = 0.0f;
		bool isFlying = false;
		bool visible = true;

		void hit(float angle, float speed, int direction);
		void update(Golf &game);
		void render(Golf &game);
	};

	class Player {
	public:
		enum class State {
			AIMING,
			WALKING,
			ADVANCING,
		};

		static constexpr float MAX_ANGLE = 0.7853982f; // 45 degrees
		static constexpr float POWER_FREQUENCY = 0.6f;
		static constexpr int BAR_LENGTH = 10;
		static constexpr float WALK_SECONDS_PER_SCREEN = 4.0f;
		static constexpr float TEE_OFFSET_FRACTION = 1.0f / 6;

		State state = State::AIMING;
		Ball ball;
		float location = 0.0f;
		float walkTarget = 0.0f;
		float speed = 0.0f;
		float power = 0.0f;
		bool charging = false;
		uint32_t chargeStartTime = 0;
		bool holed = false;

		void startCharge(Golf &game);
		void release(Golf &game);
		void walk(Golf &game);
		void update(Golf &game);
		void render(Golf &game);
	};

	static constexpr int FIELD_SCREENS = 20;
	static constexpr int HOLE_COUNT = 18;
	static constexpr float START_RADIUS_FRACTION = 1.0f / 10;
	static constexpr float END_RADIUS_FRACTION = 1.0f / 60;
	static constexpr float SCROLL_SECONDS = 10.0f;
	static constexpr int MAX_OBSTACLES_PER_GAP = 3;
	static constexpr float BASE_OBSTACLE_SIZE_FRACTION = 1.0f / 6;
	static constexpr float CONCRETE_CLEARANCE_FRACTION = 1.0f / 8;

	Hole holes[HOLE_COUNT];
	int currentHole = 0;
	Obstacle obstacles[(HOLE_COUNT - 1) * MAX_OBSTACLES_PER_GAP];
	int obstacleCount = 0;
	Player player;

	float maxSpeed;
	float fieldLength;
	float scrollSpeed;
	int scrollDirection = 0;
	float viewportOffset = 0.0f;

	void placeObstacles();
	bool fits(Obstacle &obstacle, int first);
	Obstacle *terrainAt(float location);
	void updateViewport();

public:
	Golf();

	void loop();
	void command(uint8_t pad, Command command);
};

#endif
