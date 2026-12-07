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

## Audio

### Built-in sounds

The simplest sound is one of the system's built-in ones — a complete, ready-to-play sound, nothing to configure:

```cpp
system.audio.play(SystemSound::EXPLOSION);
```

### Built-in samples

Some are recordings instead of synthesized tones — play those with `playSample` instead:

```cpp
system.audio.playSample(SystemSample::BOOING);
```

### Custom sounds

For a sound of your own, play a waveform at a note for a duration through `system.audio`:

```cpp
playNote(note, waveform, duration);
```

This plays a square wave at note C4 for half a second:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 0.5);
```

For exact control over the pitch instead of a musical note, use `playCustom` with a frequency in Hz:

```cpp
system.audio.playCustom(880, Waveform::SQUARE, 0.5);
```

### Envelope

`attack`, `decay`, `sustain`, and `release` come right after `duration`, in that order:

- `attack` — the fade-in time.
- `decay` — the time to settle from full volume down to the `sustain` level.
- `sustain` — the held volume level (0 to 1, not a time).
- `release` — the fade-out time after the note ends.

```cpp
playNote(note, waveform, duration, attack, decay, sustain, release);
```

The same square wave, now with a short attack and a longer release:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 0.5, 0.05, 0.1, 0.6, 0.2);
```

### Filter

`cutoff` and `resonance` shape the tone by cutting frequencies above a point:

- `cutoff` — the cutoff frequency, in Hz.
- `resonance` — how pronounced the peak is right at the cutoff.

```cpp
playNote(note, waveform, duration, attack, decay, sustain, release, cutoff, resonance);
```

A square wave muffled down to 400Hz, with a pronounced resonance peak:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 1.0, 0.05, 0.1, 0.6, 0.2, 400, 0.6);
```

### LFO

For modulation, you need an LFO — a second, slower waveform that doesn't make sound itself, but moves something else over time:

- `lfoWaveform` — the shape of the modulation wave, same `Waveform` values as the synth itself.
- `lfoFrequency` — how fast it cycles, in Hz.
- `lfoAmount` — how strongly it modulates the destination.
- `lfoDestination` — what it modulates: `PITCH` for vibrato, `VOLUME` for tremolo, or `CUTOFF` for a wah-like sweep.

Vibrato — a 6Hz LFO wobbling the pitch by 2%:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 1.0, 0.05, 0.1, 0.6, 0.2, NAN, NAN, Waveform::SINUS, 6.0, 0.02, LFODestination::PITCH);
```

Tremolo — the same 6Hz LFO, now wobbling the volume by 50%:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 1.0, 0.05, 0.1, 0.6, 0.2, NAN, NAN, Waveform::SINUS, 6.0, 0.5, LFODestination::VOLUME);
```

Wah — a slower 2Hz LFO wobbling the filter cutoff by 80%:

```cpp
system.audio.playNote(Note::C4, Waveform::SQUARE, 1.0, 0.05, 0.1, 0.6, 0.2, NAN, NAN, Waveform::SINUS, 2.0, 0.8, LFODestination::CUTOFF);
```


# Appendix

## System buttons

| Button | Multi-game console | Single-app (mains) | Single-app (battery) |
|---|---|---|---|
| Power | + | - | Optional |
| Menu | + | - | - |
| Play/Pause | + | - | - |
| BT/BLE | Optional | Optional | Optional |

## Wiring

### Display Slot Pinout

| Pin | Function |
|---|---|
| 1 | VCC |
| 2 | DATA |
| 3 | GND |

### Accessory Slot Pinout

| Pin | Name |
|-----|------|
| 1 | VCC |
| 2 | DATA |
| 3 | SCLK |
| 4 | MOSI |
| 5 | MISO |
| 6 | CS |
| 7 | CS2 |
| 8 | D/C	|
| 9 | RST	|
| 10 | GND	|

### Control Slot Pinout

| Pin | Name |
|---|---|
| 1 | VCC |
| 2 | Left Button|
| 3 | Right Button |
| 4 | Up Button |
| 5 | Down Button |
| 6 | Fire Button |
| 7 | Fire 2 Button |
| 8 | Button A |
| 9 | Button B |
| 10 | Button C |
| 11 | Button D |
| 12 | Encoder Button |
| 13 | Encoder clock |
| 14 | Encoder data |
| 15 | Encoder 2 Button|
| 16 | Encoder 2 clock |
| 17 | Encoder 2 data |
| 18 | Joystick X |
| 19 | Joystick Y |
| 20 | GND	|

### Data connector pinout

| Pin | Name | Description |
|-----|------|-------------|
| 1	 | +5V	| 5 V DC power input |
| 2	 | GND	| Common ground |
| 3	 | DATA | Bidirectional data |
| 4	 | AUDIO | Global audio pcm stream (same mix on both ends) |
| 5	 | LOCAL_AUDIO | Local audio pcm stream (spatial mix optimized for this end) |
