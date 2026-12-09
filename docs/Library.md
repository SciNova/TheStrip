# Library

## Apps

### ColorLight

A dual white/color mode lamp with smooth fades.

- Toggle (FIRE, A, B, C, D)
- Level (UP/DOWN)
- Mode (FIRE2)
- Temperature (RIGHT/LEFT)

### MoodLight

An ambient plasma lamp with themes.

- Theme (FIRE, FIRE2, A, B, C, D)
- Speed (UP/DOWN, RIGHT/LEFT)

Themes: sky, mature, fireplace

### Dices

1 to 5 rolling dice, as many as fit at the strip's resolution with a real gap between them.

- Change dice count (LEFT/RIGHT)
- Roll (any other button)

### Timer

A countdown timer: two dice show the minutes, a progress bar drains alongside as time runs out, then it beeps and returns to setup with the same value loaded.

- Adjust minutes (LEFT/RIGHT: ones, UP/DOWN: tens)
- Start/pause/resume (FIRE)

### Sign

A general-purpose warning/attention sign: 5 modes browsed with the arrows - Left/Right (full-strip chasing snake), Hazard (two snakes from the center outward), Stop (solid red), Go (solid green).

- Browse modes (LEFT/RIGHT, UP/DOWN, clamped at the ends)

### Signaler

A vehicle rear light: amber turn signals and hazards as an outward-chasing snake, brake/position light in the center, and reverse lights that carve two white segments out of the center bar.

- Turn signal (LEFT/RIGHT, press again to cancel)
- Hazards (FIRE2, press again to cancel)
- Brake (DOWN, held)
- Reverse (UP, toggle)
- Horn (FIRE, held)


## Games

### DemoScene

A tribute to the 90s demoscene.

- Next (UP, RIGHT, FIRE, FIRE2, A, B, C, D)
- Prev: (LEFT, DOWN).

Effects: Fractal Mountain, Starfield Warp, Fireworks, Interference, Aurora Borealis, Digital Rain, Copper Bars, Scanner, Reactive Burst, Bouncing Balls.

### Darts

A timing game modeled on real darts. A needle sweeps back and forth across a dartboard of concentric rings; starting the sweep and then stopping it throws a dart wherever the needle currently is, scoring according to which ring it lands in. It gets progressively harder as play goes on.

### Dino

The Chrome dinosaur runner. An endless runner where oncoming obstacles of varying height must be jumped over.

### FlappyBird

A bird falls under gravity and flaps upward, needing to pass through a gap in terrain closing in from both sides, which narrows and grows more erratic over time.

### Pacman

The classic Pac-Man. The player eats pellets while hunted by four ghosts, each with its own chase style; a magic pellet turns the hunt around, letting the ghosts be eaten instead.

Ghosts: Blinky, Pinky, Inky, Clyde.

### Race

![Race icon](../apps/Race/Icon/icon.svg)

Two players race side by side, going back and forth across the full length, each full pass counting as a lap. Whoever completes the required number of laps first wins.

### Simon

![Simon icon](../apps/Simon/Icon/icon.svg)

The classic Simon. Each level adds one more color to a growing sequence that plays back as lights and tones; the player repeats it by pressing the matching colors in order. A wrong press restarts the level; the progress bar climbs through bronze, silver, and gold thirds as levels go up.

### Simon3

![Simon3 icon](../apps/Simon3/Icon/icon.svg)

A simpler 3-color Simon, otherwise identical.

### Slots

A three-reel fruit machine. Spinning settles each reel on a random symbol, and three matching symbols across the centre is a win.

Symbols: Apple, Banana, Grape, Orange, Cherry, Lemon, Watermelon, Blackberry, Strawberry.

### Stack

The player defends against an approaching line of colored pixels (snake) that drifts steadily toward the player's fixed position at one end of the strip. The snake is composed of a sequence of red, green, and blue dots separated by gaps.

When a bullet of the correct color is fired, the leading dot is removed and the snake shortens. If the bullet's color doesn't match the leading dot, it instead becomes a new dot added to the front of the snake, lengthening it and bringing it closer to the player. The snake's drift speed and number of dots increase with each level, while the gaps between dots decrease.

### Stack4

A harder 4-color Stack, otherwise identical.

## Drafts

### Pong

The classic two-player game of Pong, won by whoever scores the required number of points first.

### Hanukkah

A single-player game themed around lighting a hanukia for Hanukkah, avoiding ghosts while lighting all eight candles.


## 2D

### Maze2D

A first-person maze navigation game, escaping increasingly complex mazes by finding the exit.

---


### Apps

| Game | Code | Play | Sound | Panels |
|---|---|---|---|---|
| ColorLight | ✓ | ✓ | | ✓ |
| Dices | | | | |
| StopWatch | | | | |
| DemoScene | | | | |
| MoodLight | ✓ | ✓ | | ✓ |

### Games

| Game | Code | Play | Sound | Panels |
|---|---|---|---|---|
| Darts | | | | |
| Dino | | | | |
| FlappyBird | | | | |
| Pacman | | | | |
| Race | | | | |
| Simon | | | | |
| Simon3 | | | | |
| Slots | | | | |
| Stack | | | | |
| Stack4 | | | | |

### Development

| Game | Code | Play | Sound | Panels |
|---|---|---|---|---|
| Golf | | | | |
| Bomberman | | | | |
| Breakout | | | | |
| MemoryMatch | | ✓ | | |

### Drafts

| Game | Code | Play | Sound | Panels |
|---|---|---|---|---|
| AsteroidsZ | | | | |
| Blackjack | | | | |
| Cars | | | | |
| CentipedeZ | | | | |
| Fishing | | | | |
| Frogger | | | | |
| Hanukkah | | | | |
| LunarLander | | | | |
| MissileCommand | | | | |
| Pachinko | | | | |
| Pinball | | | | |
| Pong | | | | |
| QuickDraw | | | | |
| RhythmTap | | | | |
| Shuffleboard | | | | |
| Sprint | | | | |
| Submarine | | | | |
| TowerDefense | | | | |
| TreasureHunt | | | | |
| TugOfWar | | | | |
| WhackAMole | | | | |

### 2D

| Game | Code | Play | Sound | Panels |
|---|---|---|---|---|
| Highway2D | | | | |
| Maze2D | | | | |
| Shooter2D | | | | |
| Snake2D | | | | |
| SpaceInvaders2D | | | | |


## Status

Stack 1.0 (16 May 2026): Fully playable. Snake of colored dots approaches player; player shoots matching bullets to remove the leading dot (wrong colors add a dot). Bullets have a fading trail, correct hits trigger a dot explosion with alpha fade. Levels increase dot count and snake speed. Gap narrowing with level is not yet implemented.

Slots 1.0 (17 May 2026): Fully playable. Three wheels with fruit symbols spin on button press, each with random speed and duration; jackpot win when all three match. Cylinder brightness gradient and click sounds during spin.

Simon 1.0 (17 May 2026): Fully playable. Player repeats an ever‑growing color‑and‑tone sequence; a wrong answer restarts the current level. The game spans 21 levels — conquering the full strip triggers the victory ending.

Race 1.0 (17 May 2026): Fully playable. Two players, each controlled by a single button; boosting accelerates their racer while friction gradually slows them down. Bouncing off strip ends, laps counted by total distance travelled. Colored progress bars grow from each player's side toward the centre; first to reach the finish line wins.

Darts 1.0 (6 Nov 2026): Fully playable. A needle sweeps continuously across a four-ring target; one press arms the sweep, a second freezes it and scores whichever ring it lands on. Fixed 48 darts across 12 levels, with needle speed and target size both easing from gentle to punishing as levels climb. One progress bar tracks darts thrown, the other shows score as a fraction of the maximum, changing color through four ranks as it climbs — no lives or retries, just how high a score you reach before the darts run out.

FlappyBird: Bird falls with gravity, one button boosts upward; top and bottom terrain walls move randomly with shrinking gap and increasing fluctuation/speed.

Pacman: Player moves bidirectionally along linear strip using two buttons; collects regular and power pellets that temporarily change player state; progresses through 10 levels with increasing power pellet density.

MoodLight: Shows continuous rainbow gradient; three buttons control speed (increase, decrease, reset).


