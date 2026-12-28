#ifndef STACK_H
#define STACK_H

#include "config.h"
#include "Game.h"
#include "Command.h"
#include "Sprite.h"

class Stack : public Game {
private:
	static constexpr float START_SPEED = 8.0f;
	static constexpr float END_SPEED = 12.0f;
	static constexpr int MAX_BULLETS = RESOLUTION;
	// the snake's dots, plus one for every miss before it reaches the player
	static constexpr int MAX_DOTS = 2 * RESOLUTION;

	static const uint32_t COLORS[4];
	static const int SCALE[15];

	// a dot of the snake: one pixel, with room around it for its explosion
	class Dot : public Sprite {
	public:
		static constexpr int EXPLOSION_DIAMETER = 21;
		static constexpr uint32_t EXPLOSION_DURATION = 500000;

		uint32_t color;
		int gap;
		bool exploding = false;
		bool gone = false;

		Dot(Stack &game, uint32_t color, int gap);
		void explode();
		void update();

	private:
		Stack *game;
		uint32_t explosionTime = 0;
	};

	// a shot: a tail of 20 pixels getting brighter toward its head
	class Bullet : public Sprite {
	public:
		static constexpr float SPEED = 60.0f;

		uint32_t color;

		Bullet(Stack &game, uint32_t color);
		void update();

	private:
		Stack *game;
		uint32_t timestamp;
	};

	Dot *dots[MAX_DOTS];
	int dotCount = 0;
	Bullet *bullets[MAX_BULLETS];
	int bulletCount = 0;

	int startDots = 0;
	int endDots = 0;
	int startGap = 0;
	int levels = 0;
	int snakePosition = 0;
	float snakeRemainder = 0.0f;
	int colors = 3;
	int selected = 0;

	void buildSnake();
	void clearDots();
	void clearBullets();
	void removeDot(int index);
	void removeBullet(int index);
	void renderSelect();
	void renderSelectEntry(int x, int w, int count, bool lit);
	void render();

public:
	Stack();
	~Stack();
	void buildLevel();
	void loop();
	void command(uint8_t pad, Command command);
};

#endif
