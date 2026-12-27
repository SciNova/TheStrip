#pragma once

class Game;

class BasePlayer {
public:
	Game* game;

	BasePlayer(Game* game);
};
