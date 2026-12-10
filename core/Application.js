import { Library } from './Library.js';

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

import { Bomberman } from '../apps-extra/Bomberman/Bomberman.js';
import { Breakout } from '../apps-extra/Breakout/Breakout.js';
import { Test } from '../apps-extra/Test/Test.js';
import { AsteroidsZ } from '../apps-extra/AsteroidsZ/AsteroidsZ.js';
import { Blackjack } from '../apps-extra/Blackjack/Blackjack.js';
import { Cars } from '../apps-extra/Cars/Cars.js';
import { CentipedeZ } from '../apps-extra/CentipedeZ/CentipedeZ.js';
import { Drag } from '../apps-extra/Drag/Drag.js';
import { Fishing } from '../apps-extra/Fishing/Fishing.js';
import { Frogger } from '../apps-extra/Frogger/Frogger.js';
import { LunarLander } from '../apps-extra/LunarLander/LunarLander.js';
import { MissileCommand } from '../apps-extra/MissileCommand/MissileCommand.js';
import { Pachinko } from '../apps-extra/Pachinko/Pachinko.js';
import { Pinball } from '../apps-extra/Pinball/Pinball.js';
import { Pong } from '../apps-extra/Pong/Pong.js';
import { QuickDraw } from '../apps-extra/QuickDraw/QuickDraw.js';
import { RhythmTap } from '../apps-extra/RhythmTap/RhythmTap.js';
import { Shuffleboard } from '../apps-extra/Shuffleboard/Shuffleboard.js';
import { Sprint } from '../apps-extra/Sprint/Sprint.js';
import { Submarine } from '../apps-extra/Submarine/Submarine.js';
import { TowerDefense } from '../apps-extra/TowerDefense/TowerDefense.js';
import { TreasureHunt } from '../apps-extra/TreasureHunt/TreasureHunt.js';
import { TugOfWar } from '../apps-extra/TugOfWar/TugOfWar.js';
import { WhackAMole } from '../apps-extra/WhackAMole/WhackAMole.js';
import { Highway2D } from '../apps-extra/Highway2D/Highway2D.js';
import { Maze2D } from '../apps-extra/Maze2D/Maze2D.js';
import { Shooter2D } from '../apps-extra/Shooter2D/Shooter2D.js';
import { Snake2D } from '../apps-extra/Snake2D/Snake2D.js';
import { SpaceInvaders2D } from '../apps-extra/SpaceInvaders2D/SpaceInvaders2D.js';

const GAMES = {
	[Library.AppID.MOOD_LIGHT]: MoodLight,
	[Library.AppID.DICES]: Dices,
	[Library.AppID.TIMER]: Timer,
	[Library.AppID.SIGN]: Sign,
	[Library.AppID.SIGNALER]: Signaler,
	[Library.AppID.DEMO_SCENE]: DemoScene,
	[Library.AppID.DARTS]: Darts,
	[Library.AppID.DINO]: Dino,
	[Library.AppID.FLAPPY_BIRD]: FlappyBird,
	[Library.AppID.PACMAN]: Pacman,
	[Library.AppID.RACE]: Race,
	[Library.AppID.SIMON]: Simon,
	[Library.AppID.SLOTS]: Slots,
	[Library.AppID.STACK]: Stack,
	[Library.AppID.GOLF]: Golf,
	[Library.AppID.MEMORY_MATCH]: MemoryMatch,
	[Library.AppID.SHOOTERS]: Shooters,

	[Library.AppID.BOMBERMAN]: Bomberman,
	[Library.AppID.BREAKOUT]: Breakout,
	[Library.AppID.TEST]: Test,
	[Library.AppID.ASTEROIDS_Z]: AsteroidsZ,
	[Library.AppID.BLACKJACK]: Blackjack,
	[Library.AppID.CARS]: Cars,
	[Library.AppID.CENTIPEDE_Z]: CentipedeZ,
	[Library.AppID.DRAG]: Drag,
	[Library.AppID.FISHING]: Fishing,
	[Library.AppID.FROGGER]: Frogger,
	[Library.AppID.LUNAR_LANDER]: LunarLander,
	[Library.AppID.MISSILE_COMMAND]: MissileCommand,
	[Library.AppID.PACHINKO]: Pachinko,
	[Library.AppID.PINBALL]: Pinball,
	[Library.AppID.PONG]: Pong,
	[Library.AppID.QUICK_DRAW]: QuickDraw,
	[Library.AppID.RHYTHM_TAP]: RhythmTap,
	[Library.AppID.SHUFFLEBOARD]: Shuffleboard,
	[Library.AppID.SPRINT]: Sprint,
	[Library.AppID.SUBMARINE]: Submarine,
	[Library.AppID.TOWER_DEFENSE]: TowerDefense,
	[Library.AppID.TREASURE_HUNT]: TreasureHunt,
	[Library.AppID.TUG_OF_WAR]: TugOfWar,
	[Library.AppID.WHACK_A_MOLE]: WhackAMole,
	[Library.AppID.HIGHWAY_2D]: Highway2D,
	[Library.AppID.MAZE_2D]: Maze2D,
	[Library.AppID.SHOOTER_2D]: Shooter2D,
	[Library.AppID.SNAKE_2D]: Snake2D,
	[Library.AppID.SPACE_INVADERS_2D]: SpaceInvaders2D,
};

export class Application {
	constructor() {
		this.GAMES = GAMES;
	}
}
