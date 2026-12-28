#ifndef BRONTOSAURUS_H
#define BRONTOSAURUS_H

#include "config.h"
#include "Game.h"
#include "Command.h"

class Brontosaurus : public Game {
private:
	class Player {
	private:
		static constexpr int LOW_SIZE = 3;
		static constexpr int HIGH_SIZE = 15;
		static constexpr float GRAVITY = 4.0f;
		static constexpr float JUMP_SPEED = 2.828f;

		float height = 0.0f;
		float speed = 0.0f;
		bool isJumping = false;

	public:
		void jump();
		void update(Brontosaurus &game);
		void render(Brontosaurus &game);
	};

	class Obstacle {
	private:
		static constexpr int LOW_SIZE = 1;
		static constexpr int HIGH_SIZE = 15;

	public:
		float height = 0.0f; // 0 = no obstacle

		void render(Brontosaurus &game, int position);
	};

	static constexpr int MIN_GAP = 50;
	static constexpr int MAX_GAP = 70;
	static constexpr float MIN_HEIGHT = 0.1f;
	static constexpr float MAX_HEIGHT = 0.5f;
	static constexpr float SPEED = 30.0f;

	Player player;
	Obstacle obstacles[RESOLUTION];
	int gap = 0;
	float positionRemainder = 0.0f;

public:
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
