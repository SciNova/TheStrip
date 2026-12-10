import { Library } from './Library.js';

// Every game, already linked in - same as every game header being
// #include-d into the MCU sketch. Nothing is ever loaded at runtime;
// System.load() just picks one of these already-resolved classes.
import { MoodLight } from '../apps/MoodLight/MoodLight.js';
import { Dices } from '../apps/Dices/Dices.js';
import { Timer } from '../apps/Timer/Timer.js';
import { Sign } from '../apps/Sign/Sign.js';
import { Signaler } from '../apps/Signaler/Signaler.js';
import { DemoScene } from '../apps/DemoScene/DemoScene.js';
import { Darts } from '../apps/Darts/Darts.js';
import { Dino } from '../apps/Dino/Dino.js';
import { FlappyBird } from '../apps/FlappyBird/FlappyBird.js';
import { Pacman } from '../apps/Pacman/Pacman.js';
import { Race } from '../apps/Race/Race.js';
import { Simon } from '../apps/Simon/Simon.js';
import { Slots } from '../apps/Slots/Slots.js';
import { Stack } from '../apps/Stack/Stack.js';
import { Golf } from '../apps/Golf/Golf.js';
import { MemoryMatch } from '../apps/MemoryMatch/MemoryMatch.js';
import { Shooters } from '../apps/Shooters/Shooters.js';

import { Bomberman } from '../drafts/Bomberman/Bomberman.js';
import { Breakout } from '../drafts/Breakout/Breakout.js';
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
	[Library.MOOD_LIGHT]: MoodLight,
	[Library.DICES]: Dices,
	[Library.TIMER]: Timer,
	[Library.SIGN]: Sign,
	[Library.SIGNALER]: Signaler,
	[Library.DEMO_SCENE]: DemoScene,
	[Library.DARTS]: Darts,
	[Library.DINO]: Dino,
	[Library.FLAPPY_BIRD]: FlappyBird,
	[Library.PACMAN]: Pacman,
	[Library.RACE]: Race,
	[Library.SIMON]: Simon,
	[Library.SLOTS]: Slots,
	[Library.STACK]: Stack,
	[Library.GOLF]: Golf,
	[Library.MEMORY_MATCH]: MemoryMatch,
	[Library.SHOOTERS]: Shooters,

	[Library.DRAFT_BOMBERMAN]: Bomberman,
	[Library.DRAFT_BREAKOUT]: Breakout,
	[Library.DRAFT_TEST]: Test,
	[Library.DRAFT_ASTEROIDS_Z]: AsteroidsZ,
	[Library.DRAFT_BLACKJACK]: Blackjack,
	[Library.DRAFT_CARS]: Cars,
	[Library.DRAFT_CENTIPEDE_Z]: CentipedeZ,
	[Library.DRAFT_DRAG]: Drag,
	[Library.DRAFT_FISHING]: Fishing,
	[Library.DRAFT_FROGGER]: Frogger,
	[Library.DRAFT_LUNAR_LANDER]: LunarLander,
	[Library.DRAFT_MISSILE_COMMAND]: MissileCommand,
	[Library.DRAFT_PACHINKO]: Pachinko,
	[Library.DRAFT_PINBALL]: Pinball,
	[Library.DRAFT_PONG]: Pong,
	[Library.DRAFT_QUICK_DRAW]: QuickDraw,
	[Library.DRAFT_RHYTHM_TAP]: RhythmTap,
	[Library.DRAFT_SHUFFLEBOARD]: Shuffleboard,
	[Library.DRAFT_SPRINT]: Sprint,
	[Library.DRAFT_SUBMARINE]: Submarine,
	[Library.DRAFT_TOWER_DEFENSE]: TowerDefense,
	[Library.DRAFT_TREASURE_HUNT]: TreasureHunt,
	[Library.DRAFT_TUG_OF_WAR]: TugOfWar,
	[Library.DRAFT_WHACK_A_MOLE]: WhackAMole,
	[Library.DRAFT_HIGHWAY_2D]: Highway2D,
	[Library.DRAFT_MAZE_2D]: Maze2D,
	[Library.DRAFT_SHOOTER_2D]: Shooter2D,
	[Library.DRAFT_SNAKE_2D]: Snake2D,
	[Library.DRAFT_SPACE_INVADERS_2D]: SpaceInvaders2D,
};

export class Application {
	constructor() {
		this.GAMES = GAMES;
	}
}
