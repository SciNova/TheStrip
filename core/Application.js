import { GameId } from './Game.js';

// Every game, already linked in - same as every game header being
// #include-d into the MCU sketch. Nothing is ever loaded at runtime;
// System.load() just picks one of these already-resolved classes.
import { WhiteLight } from '../apps/WhiteLight/WhiteLight.js';
import { ColorLight } from '../apps/ColorLight/ColorLight.js';
import { Moodlight } from '../apps/Moodlight/Moodlight.js';
import { StopWatch } from '../apps/StopWatch/StopWatch.js';
import { Dices } from '../apps/Dices/Dices.js';
import { Slots } from '../apps/Slots/Slots.js';
import { Darts } from '../apps/Darts/Darts.js';
import { Simon } from '../apps/Simon/Simon.js';
import { Stack } from '../apps/Stack/Stack.js';
import { FlappyBird } from '../apps/FlappyBird/FlappyBird.js';
import { Dino } from '../apps/Dino/Dino.js';
import { Race } from '../apps/Race/Race.js';
import { Pacman } from '../apps/Pacman/Pacman.js';
import { DemoScene } from '../apps/DemoScene/DemoScene.js';
import { Clock } from '../apps/Clock/Clock.js';

import { Bomberman } from '../drafts/Bomberman/Bomberman.js';
import { Breakout } from '../drafts/Breakout/Breakout.js';
import { Golf } from '../drafts/Golf/Golf.js';
import { MemoryMatch } from '../drafts/MemoryMatch/MemoryMatch.js';
import { Shooters } from '../drafts/Shooters/Shooters.js';
import { Test } from '../drafts/Test/Test.js';
import { AsteroidsZ } from '../drafts/AsteroidsZ/AsteroidsZ.js';
import { Blackjack } from '../drafts/Blackjack/Blackjack.js';
import { Cars } from '../drafts/Cars/Cars.js';
import { CentipedeZ } from '../drafts/CentipedeZ/CentipedeZ.js';
import { Drag } from '../drafts/Drag/Drag.js';
import { Fishing } from '../drafts/Fishing/Fishing.js';
import { Frogger } from '../drafts/Frogger/Frogger.js';
import { LunarLander } from '../drafts/LunarLander/LunarLander.js';
import { MissileCommand } from '../drafts/MissileCommand/MissileCommand.js';
import { Pachinko } from '../drafts/Pachinko/Pachinko.js';
import { Pinball } from '../drafts/Pinball/Pinball.js';
import { Pong } from '../drafts/Pong/Pong.js';
import { QuickDraw } from '../drafts/QuickDraw/QuickDraw.js';
import { RhythmTap } from '../drafts/RhythmTap/RhythmTap.js';
import { Shuffleboard } from '../drafts/Shuffleboard/Shuffleboard.js';
import { Sprint } from '../drafts/Sprint/Sprint.js';
import { Submarine } from '../drafts/Submarine/Submarine.js';
import { TowerDefense } from '../drafts/TowerDefense/TowerDefense.js';
import { TreasureHunt } from '../drafts/TreasureHunt/TreasureHunt.js';
import { TugOfWar } from '../drafts/TugOfWar/TugOfWar.js';
import { WhackAMole } from '../drafts/WhackAMole/WhackAMole.js';
import { Highway2D } from '../drafts/Highway2D/Highway2D.js';
import { Maze2D } from '../drafts/Maze2D/Maze2D.js';
import { Shooter2D } from '../drafts/Shooter2D/Shooter2D.js';
import { Snake2D } from '../drafts/Snake2D/Snake2D.js';
import { SpaceInvaders2D } from '../drafts/SpaceInvaders2D/SpaceInvaders2D.js';

const GAMES = {
	[GameId.WHITE_LIGHT]: WhiteLight,
	[GameId.COLOR_LIGHT]: ColorLight,
	[GameId.MOODLIGHT]: Moodlight,
	[GameId.STOPWATCH]: StopWatch,
	[GameId.DICES]: Dices,
	[GameId.SLOTS]: Slots,
	[GameId.DARTS]: Darts,
	[GameId.SIMON]: Simon,
	[GameId.STACK]: Stack,
	[GameId.FLAPPY_BIRD]: FlappyBird,
	[GameId.DINO]: Dino,
	[GameId.RACE]: Race,
	[GameId.PACMAN]: Pacman,
	[GameId.DEMO_SCENE]: DemoScene,
	[GameId.DRAFT_BOMBERMAN]: Bomberman,
	[GameId.DRAFT_BREAKOUT]: Breakout,
	[GameId.DRAFT_GOLF]: Golf,
	[GameId.DRAFT_MEMORY_MATCH]: MemoryMatch,
	[GameId.DRAFT_SHOOTERS]: Shooters,
	[GameId.DRAFT_TEST]: Test,
	[GameId.DRAFT_ASTEROIDS_Z]: AsteroidsZ,
	[GameId.DRAFT_BLACKJACK]: Blackjack,
	[GameId.DRAFT_CARS]: Cars,
	[GameId.DRAFT_CENTIPEDE_Z]: CentipedeZ,
	[GameId.DRAFT_DRAG]: Drag,
	[GameId.DRAFT_FISHING]: Fishing,
	[GameId.DRAFT_FROGGER]: Frogger,
	[GameId.DRAFT_LUNAR_LANDER]: LunarLander,
	[GameId.DRAFT_MISSILE_COMMAND]: MissileCommand,
	[GameId.DRAFT_PACHINKO]: Pachinko,
	[GameId.DRAFT_PINBALL]: Pinball,
	[GameId.DRAFT_PONG]: Pong,
	[GameId.DRAFT_QUICK_DRAW]: QuickDraw,
	[GameId.DRAFT_RHYTHM_TAP]: RhythmTap,
	[GameId.DRAFT_SHUFFLEBOARD]: Shuffleboard,
	[GameId.DRAFT_SPRINT]: Sprint,
	[GameId.DRAFT_SUBMARINE]: Submarine,
	[GameId.DRAFT_TOWER_DEFENSE]: TowerDefense,
	[GameId.DRAFT_TREASURE_HUNT]: TreasureHunt,
	[GameId.DRAFT_TUG_OF_WAR]: TugOfWar,
	[GameId.DRAFT_WHACK_A_MOLE]: WhackAMole,
	[GameId.DRAFT_HIGHWAY_2D]: Highway2D,
	[GameId.DRAFT_MAZE_2D]: Maze2D,
	[GameId.DRAFT_SHOOTER_2D]: Shooter2D,
	[GameId.DRAFT_SNAKE_2D]: Snake2D,
	[GameId.DRAFT_SPACE_INVADERS_2D]: SpaceInvaders2D,

	[GameId.CLOCK]: Clock,
};

export class Application {
	constructor() {
		this.GAMES = GAMES;
	}
}
