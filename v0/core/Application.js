import { Library } from '../../var/v0/Library.js';

import { MoodLight } from '../programs/MoodLight/MoodLight.js';
import { Cubes } from '../programs/Cubes/Cubes.js';
import { Timer } from '../programs/Timer/Timer.js';
import { Sign } from '../programs/Sign/Sign.js';
import { Signaler } from '../programs/Signaler/Signaler.js';
import { DemoScene } from '../programs/DemoScene/DemoScene.js';
import { Darts } from '../programs/Darts/Darts.js';
import { Brontosaurus } from '../programs/Brontosaurus/Brontosaurus.js';
import { FloppyPixel } from '../programs/FloppyPixel/FloppyPixel.js';
import { YellowDot } from '../programs/YellowDot/YellowDot.js';
import { Race } from '../programs/Race/Race.js';
import { Sequence } from '../programs/Sequence/Sequence.js';
import { Slots } from '../programs/Slots/Slots.js';
import { Stack } from '../programs/Stack/Stack.js';
import { Golf } from '../programs/Golf/Golf.js';
import { MemoryMatch } from '../programs/MemoryMatch/MemoryMatch.js';
import { Shooters } from '../programs/Shooters/Shooters.js';

import { Explosions } from '../programs-extra/Explosions/Explosions.js';
import { Bricks } from '../programs-extra/Bricks/Bricks.js';
import { Test } from '../programs-extra/Test/Test.js';
import { Comets2D } from '../programs-extra/Comets2D/Comets2D.js';
import { Blackjack } from '../programs-extra/Blackjack/Blackjack.js';
import { Cars } from '../programs-extra/Cars/Cars.js';
import { CreepyCrawly2D } from '../programs-extra/CreepyCrawly2D/CreepyCrawly2D.js';
import { Drag } from '../programs-extra/Drag/Drag.js';
import { Fishing } from '../programs-extra/Fishing/Fishing.js';
import { Barbourula } from '../programs-extra/Barbourula/Barbourula.js';
import { MarsDescender } from '../programs-extra/MarsDescender/MarsDescender.js';
import { RocketControl2D } from '../programs-extra/RocketControl2D/RocketControl2D.js';
import { Pachinko } from '../programs-extra/Pachinko/Pachinko.js';
import { Pinball } from '../programs-extra/Pinball/Pinball.js';
import { Boink } from '../programs-extra/Boink/Boink.js';
import { QuickDraw } from '../programs-extra/QuickDraw/QuickDraw.js';
import { LuteChampion } from '../programs-extra/LuteChampion/LuteChampion.js';
import { Shuffleboard } from '../programs-extra/Shuffleboard/Shuffleboard.js';
import { Sprint } from '../programs-extra/Sprint/Sprint.js';
import { Submarine } from '../programs-extra/Submarine/Submarine.js';
import { TowerDefense } from '../programs-extra/TowerDefense/TowerDefense.js';
import { TreasureHunt } from '../programs-extra/TreasureHunt/TreasureHunt.js';
import { TugOfWar } from '../programs-extra/TugOfWar/TugOfWar.js';
import { SmackABug } from '../programs-extra/SmackABug/SmackABug.js';
import { Highway2D } from '../programs-extra/Highway2D/Highway2D.js';
import { Maze2D } from '../programs-extra/Maze2D/Maze2D.js';
import { Shooter2D } from '../programs-extra/Shooter2D/Shooter2D.js';
import { Snake2D } from '../programs-extra/Snake2D/Snake2D.js';
import { CyberIntruders2D } from '../programs-extra/CyberIntruders2D/CyberIntruders2D.js';

const GAMES = {
	[Library.AppID.MOOD_LIGHT]: MoodLight,
	[Library.AppID.CUBES]: Cubes,
	[Library.AppID.TIMER]: Timer,
	[Library.AppID.SIGN]: Sign,
	[Library.AppID.SIGNALER]: Signaler,
	[Library.AppID.DEMO_SCENE]: DemoScene,
	[Library.AppID.DARTS]: Darts,
	[Library.AppID.BRONTOSAURUS]: Brontosaurus,
	[Library.AppID.FLOPPY_PIXEL]: FloppyPixel,
	[Library.AppID.YELLOW_DOT]: YellowDot,
	[Library.AppID.RACE]: Race,
	[Library.AppID.SEQUENCE]: Sequence,
	[Library.AppID.SLOTS]: Slots,
	[Library.AppID.STACK]: Stack,
	[Library.AppID.GOLF]: Golf,
	[Library.AppID.MEMORY_MATCH]: MemoryMatch,
	[Library.AppID.SHOOTERS]: Shooters,

	[Library.AppID.EXPLOSIONS]: Explosions,
	[Library.AppID.BRICKS]: Bricks,
	[Library.AppID.TEST]: Test,
	[Library.AppID.COMETS_2D]: Comets2D,
	[Library.AppID.BLACKJACK]: Blackjack,
	[Library.AppID.CARS]: Cars,
	[Library.AppID.CREEPY_CRAWLY_2D]: CreepyCrawly2D,
	[Library.AppID.DRAG]: Drag,
	[Library.AppID.FISHING]: Fishing,
	[Library.AppID.BARBOURULA]: Barbourula,
	[Library.AppID.MARS_DESCENDER]: MarsDescender,
	[Library.AppID.ROCKET_CONTROL_2D]: RocketControl2D,
	[Library.AppID.PACHINKO]: Pachinko,
	[Library.AppID.PINBALL]: Pinball,
	[Library.AppID.BOINK]: Boink,
	[Library.AppID.QUICK_DRAW]: QuickDraw,
	[Library.AppID.LUTE_CHAMPION]: LuteChampion,
	[Library.AppID.SHUFFLEBOARD]: Shuffleboard,
	[Library.AppID.SPRINT]: Sprint,
	[Library.AppID.SUBMARINE]: Submarine,
	[Library.AppID.TOWER_DEFENSE]: TowerDefense,
	[Library.AppID.TREASURE_HUNT]: TreasureHunt,
	[Library.AppID.TUG_OF_WAR]: TugOfWar,
	[Library.AppID.SMACK_A_BUG]: SmackABug,
	[Library.AppID.HIGHWAY_2D]: Highway2D,
	[Library.AppID.MAZE_2D]: Maze2D,
	[Library.AppID.SHOOTER_2D]: Shooter2D,
	[Library.AppID.SNAKE_2D]: Snake2D,
	[Library.AppID.CYBER_INTRUDERS_2D]: CyberIntruders2D,
};

export class Application {
	constructor() {
		this.GAMES = GAMES;
	}
}
