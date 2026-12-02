# Developer Manual

## Creating a game

A game is created by subclassing `Game` and implementing `loop()`, which the system calls once per frame.

```cpp
class MyGame : public Game {
public:
	MyGame() {
		// game initialization
	}

	void loop() override {
		// game logic
	}
};
```

## Lighting pixels

`pixels` holds one color per LED on the strip. Light a pixel by assigning a color to its index:

```cpp
void loop() override {
	pixels[0] = Color::RED;
}
```

Colors are named constants on `Color`; `Color::OFF` turns a pixel off. Hex literals are also accepted, but named constants are easier to read.

## Timing

Time is exposed through `system` in three values:

- `system.clock.time` — the current time.
- `system.clock.delta` — the time elapsed since the previous frame.
- `system.uptime` — the time elapsed since power-on. Resets on power-cycle.

Use `clock.time` for anything that changes on a fixed schedule. The following example toggles the first pixel once per second:

```cpp
void loop() override {
	if ((int)system.clock.time % 2 == 0) {
		pixels[0] = Color::RED;
	} else {
		pixels[0] = Color::OFF;
	}
}
```

`clear()` sets every pixel to `Color::OFF`, and `resolution` is the number of LEDs on the strip.

Use `clock.delta` for motion that must be independent of frame rate:

```cpp
class MyGame : public Game {
	float position = 0;

	void loop() override {
		position += 10 * system.clock.delta;
		clear();
		pixels[(int)position % resolution] = Color::RED;
	}
};
```

## Input

Override `handleInput()` to receive input. The system calls it whenever a button is pressed or released, passing the pad and the command:

```cpp
void handleInput(int pad, int command) override {
	if (command == Command::FIRE_PRESS) {
		pixels[0] = Color::RED;
	} else if (command == Command::FIRE_RELEASE) {
		pixels[0] = Color::OFF;
	}
}
```

`command` identifies the button and whether it was pressed or released — each is reported as a separate command.

In a two-player game, `pad` distinguishes the two pads:

```cpp
void handleInput(int pad, int command) override {
	if (pad == 0) {
		if (command == Command::FIRE_PRESS) {
			pixels[0] = Color::RED;
		} else if (command == Command::FIRE_RELEASE) {
			pixels[0] = Color::OFF;
		}
	} else if (pad == 1) {
		if (command == Command::FIRE_PRESS) {
			pixels[1] = Color::BLUE;
		} else if (command == Command::FIRE_RELEASE) {
			pixels[1] = Color::OFF;
		}
	}
}
```
