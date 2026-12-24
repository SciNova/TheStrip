# Public API

Everything needed to write a program. The headers are in `programs/`.

## Program

The base class of every program.

### Entry points

`create()` - creates the program.

`loop()` - runs the program, once per kernal loop.

`destroy()` - frees what the program has allocated.

`command(command)` - receives a `Command`.

### Time

`time` - the program's own clock, in microseconds. It moves one audio sample at a time, and stands still while the program is paused.

`delta` - the microseconds that passed since the program's previous loop.

`delayTime` - the microseconds left to wait. The kernal counts it down to 0.

### Display

`pixels` - the color of each LED, as `0xRRGGBB`.

`resolution` - the number of LEDs in use.

`clear()` - clears all pixels to black.

`hsvToRgb(h, s, v)` - the color with hue `h`, saturation `s` and value `v`, each 0 to 1.

### Sound

`play(sound)` - plays a `Sound` of the strip, in the current theme.

`play(bleep, blop)` - plays the program's own sound: the `Blop` in the modern theme, the `Bleep` in the retro theme or if there is no `Blop`.

`play(bleep)` - plays a `Bleep` in any theme.

`play(blop)` - plays a `Blop` in the modern theme only.

### Random

`seed(x)` - seeds the random number generator.

`rnd()` - a random value, 0 to 1.

### Math

`abs(x)` - the absolute value of `x`.

`floor(x)` - the largest integer less than or equal to `x`.

`ceil(x)` - the smallest integer greater than or equal to `x`.

`trunc(x)` - `x` rounded towards zero.

`round(x)` - `x` rounded to the nearest integer. A fraction below 0.5 rounds down, 0.5 and above rounds up.

`mod(x, y)` - the remainder of `x` divided by `y`.

`min(x, y)` - the smaller of `x` and `y`.

`max(x, y)` - the larger of `x` and `y`.

`hypot(x, y)` - the length of the vector `(x, y)`.

### Trigonometry

`sin(x)` - the sine of `x`.

`cos(x)` - the cosine of `x`.

`tan(x)` - the tangent of `x`.

`asin(x)` - the arcsine of `x`.

`acos(x)` - the arccosine of `x`.

`atan(x)` - the arctangent of `x`.

`atan2(y, x)` - the angle, in radians, of the vector `(x, y)`.

`sinh(x)` - the hyperbolic sine of `x`.

`cosh(x)` - the hyperbolic cosine of `x`.

`tanh(x)` - the hyperbolic tangent of `x`.

`asinh(x)` - the inverse hyperbolic sine of `x`.

`acosh(x)` - the inverse hyperbolic cosine of `x`.

`atanh(x)` - the inverse hyperbolic tangent of `x`.

### Exponential

`exp(x)` - e raised to the power `x`.

`log(x)` - the natural logarithm of `x`.

`log2(x)` - the base-2 logarithm of `x`.

`log10(x)` - the base-10 logarithm of `x`.

`pow(x, y)` - `x` raised to the power `y`.

`sqrt(x)` - the square root of `x`.

`cbrt(x)` - the cube root of `x`.

## Game

The base class of every game. It is a `Program`.

## Command

One byte, sent to `command()`.

### Buttons

- `A_PRESS`, `A_RELEASE` - the A button. `B`, `C`, `D`, `X`, `Y`, `Z` and `W` have the same two.
- `FIRE_PRESS`, `FIRE_RELEASE` - the fire button.
- `FIRE2_PRESS`, `FIRE2_RELEASE` - the second fire button.
- `UP_PRESS`, `UP_RELEASE` - the up button. `DOWN`, `LEFT` and `RIGHT` have the same two.
- `PREV_SHORT_PRESS`, `PREV_LONG_PRESS` - the previous button.
- `NEXT_SHORT_PRESS`, `NEXT_LONG_PRESS` - the next button.

### Encoders and joystick

- `ENCODER_LEFT`, `ENCODER_RIGHT` - one step of the encoder.
- `ENCODER2_LEFT`, `ENCODER2_RIGHT` - one step of the second encoder.
- `JOYSTICK_X`, `JOYSTICK_Y` - the position of the joystick.

### Sensors

- `ACCELERATION`, `ROTATIONAL_SPEED`, `MAGNETIC_FIELD` - the motion sensors.
- `LOCATION` - the GPS position.
- `BAROMETRIC_PRESSURE`, `TEMPERATURE`, `HUMIDITY` - the environment sensors.

### Car

- `CAN_BRAKE`, `CAN_TURN_LEFT`, `CAN_TURN_RIGHT` - the signals of the car.

### System

- `POWER_SHORT_PRESS`, `POWER_LONG_PRESS` - the power button.
- `MENU_SHORT_PRESS`, `MENU_LONG_PRESS` - the menu button.
- `PLAY_PAUSE_PRESS` - the play/pause button.
- `BT_BLE_SHORT_PRESS`, `BT_BLE_LONG_PRESS` - the BT/BLE button.
- `FIRMWARE_START`, `FIRMWARE_DATA`, `FIRMWARE_END` - a firmware update.
- `CUSTOMIZE` - the settings.

## Color

The CSS colors by name, as `0xRRGGBB`, from `ALICE_BLUE` to `YELLOW_GREEN`.

`OFF` - black.

## Sound

The sounds of the strip.

- `SUCCESS` - something bigger was completed, like a level.
- `FAILURE` - something bigger was lost, like a level.
- `HIT` - a single step or shot went well.
- `MISS` - a single step or shot went wrong.
- `SPAWN` - something appeared.
- `WARNING` - watch out.
- `SHOOT` - a shot.
- `EXPLOSION` - an explosion.
- `TICK` - a tick.
- `CHECKPOINT` - a checkpoint was reached.

## Bleep

A synth sound.

`waveform` - the `WaveformType`.

`frequency` - the frequency, in Hz.

`volume` - the volume, 0 to 1.

`envelope.attack` - the attack length, in microseconds.

`envelope.decay` - the decay length, in microseconds.

`envelope.sustain` - the sustain level, 0 to 1.

`envelope.release` - the release length, in microseconds.

`envelope.duration` - the length before the release, in microseconds. 0 holds until it is released.

`filter.cutoff` - the cutoff frequency, in Hz. 0 is no filter.

`filter.resonance` - the peak at the cutoff, 0 to 1.

`lfo.waveform` - how it moves, a `WaveformType`.

`lfo.frequency` - how fast it moves, in Hz.

`lfo.destination` - what it moves.

- `PITCH` - the frequency.
- `VOLUME` - the volume.
- `CUTOFF` - the cutoff of the filter.

`lfo.amount` - how much it moves, 0 to 1. 0 is no movement.

## Blop

A recorded sound.

`size` - the number of samples.

`data` - the samples, 16-bit signed, at the sample rate of the kernal.

## Align

- `CENTER` - centered on the position.
- `FORWARD` - from the position forward.
- `BACKWARD` - from the position backward.

## Edge

- `CLIP` - pixels past the end are cut off.
- `MIRROR` - pixels past the end are reflected back.
- `WRAP` - pixels past the end continue at the other end.

# Kernal API

How the system works inside. The headers are in `kernal/` and `audio/`.

## Kernal

`time` - the kernal's own clock, in microseconds. It moves one audio sample at a time.

`delta` - the microseconds of the last audio sample.

`uptime.seconds` - the seconds since the system started.

`uptime.microseconds` - the microseconds within the current second, from 0 to 999999.

`state` - the system's current state.

- `OFF` - the system is powered off.
- `LAUNCHER` - the launcher is active.
- `PROGRAM` - a program is active.

`paused` - whether the program is paused.

`pixels` - the color of each LED, as `0xRRGGBB`.

`resolution` - the number of LEDs in use.

`program` - the current program.

`theme` - which sounds are played.

- `RETRO` - the bleeps.
- `MODERN` - the blops.

`bleeps` - the retro sounds, or nothing if they are not included.

`blops` - the modern sounds, or nothing if they are not included.

`tck` - internal, the platform's clock at the last loop.

`refresh` - internal, the platform's clock when the strip was last updated.

#### Functions

`init()` - starts the system and creates the program again.

`loop()` - advances the clocks, updates the strip and runs the program.

`command(command)` - handles the system commands and passes the others on to the program.

- `POWER_SHORT_PRESS` - switches between `OFF` and `PROGRAM`.
- `POWER_LONG_PRESS` - restarts the system.
- `PLAY_PAUSE_PRESS` - pauses or continues the program.
- `MENU_LONG_PRESS` - restarts the program.

## Executable

The base class of everything the kernal can run. `Program` and `Launcher` extend it. It has everything listed under `Program`.

## Launcher

The base class of every launcher. It is an `Executable`.

## Header

The four entry points of an executable.

`create` - creates it.

`loop` - runs it.

`destroy` - frees what it has allocated.

`command` - receives a `Command`.

## Platform

What every platform has to supply.

`GETTIME()` - the platform's clock, in microseconds.

`RANDOM()` - a random value, 0 to 1.

`SEED(value)` - seeds the random number generator.

`RENDER()` - shows the pixels on the strip.

`READ_BUTTONS()` - reads the buttons of the wired pads.

## Input

### Button

`state` - the current state.

- `IDLE` - not pressed.
- `PRESS` - pressed.
- `HOLD` - held.

`pressTimestamp` - when it was pressed, in kernal time.

`held` - whether the hold was already reported.

#### Functions

`process(value)` - takes the current level of the button and returns what happened.

- `NONE` - nothing.
- `PRESS` - it was pressed.
- `HOLD` - it has been held for 5 seconds.
- `RELEASE` - it was released before a hold.
- `HOLDRELEASE` - it was released after a hold.

### Pad

`hostPad` and `guestPad` are the two wired pads.

`pinsIn` - the level of every button, one bit each.

#### Functions

`init()` - resets all buttons.

`loop()` - processes all buttons and sends their commands to the kernal.

## Sound

### WaveformType

- `NONE` - silence.
- `SINUS` - a sine wave.
- `SQUARE` - a square wave.
- `SAWTOOTH` - a sawtooth wave, rising.
- `NOISE` - random noise. A new value is taken at every period of the frequency.
- `WASTOOTH` - a sawtooth backwards, falling instead of rising.
- `NISUS` - a sine wave, starting downwards.
- `SUARQE` - a square wave, starting low.

### VCO

`frequency` - the frequency to generate, in Hz.

`waveform` - which shape to generate.

`control` - the modulation signal, -1 to 1.

`amount` - the modulation depth, 0 to 1.

`audio_out` - the generated sample, -1 to 1.

`phase` - internal state.

#### Functions

`render()` - advances the oscillator by one sample.

### VCF

`audio_in` - the signal to filter.

`cutoff` - the cutoff frequency, in Hz.

`resonance` - the peak at the cutoff, 0 to 1.

`control` - the modulation signal for the cutoff, -1 to 1.

`amount` - the modulation depth, 0 to 1.

`audio_out` - the filtered sample.

`lp`, `bp` - internal state.

#### Functions

`render()` - advances the filter by one sample.

### VCA

`audio_in` - the signal to shape.

`control` - the modulation signal, -1 to 1.

`amount` - the modulation depth, 0 to 1.

`audio_out` - the shaped sample.

#### Functions

`render()` - applies the gain.

### ADSR

`audio_in` - the signal to shape.

`envelope.attack` - the attack length, in microseconds.

`envelope.decay` - the decay length, in microseconds.

`envelope.sustain` - the sustain level, 0 to 1.

`envelope.release` - the release length, in microseconds.

`envelope.duration` - the length before the release, in microseconds. 0 holds until `release()` is called.

`audio_out` - the shaped sample.

#### Functions

`render(time)` - shapes one sample, `time` microseconds after the start.

`release(time)` - ends the hold and starts the release, `time` microseconds after the start.

### Phon

One bleep or blop, playing now.

`start` - when it began, in the time of whoever plays it.

`bleep` - the `Bleep` it plays, or nothing.

`blop` - the `Blop` it plays, or nothing. A phon without both is free.

`vco`, `lfo`, `vcf`, `vca`, `adsr` - make the sound of the bleep.

#### Functions

`play(bleep, time)`, `play(blop, time)` - starts playing.

`render(time)` - returns the sample at `time`. A phon that has ended becomes free.

### PhonMaster

`phonMaster` plays all phons.

`program` - the phons of the program. There are `POLYPHONY` of them.

`uroboros` - where the finished samples go.

#### Functions

`play(bleep, time)`, `play(blop, time)` - plays it in a free phon, or in the oldest one if none is free.

`render(time)` - mixes the phons into one sample.

`silence()` - makes one silent sample.

`clear()` - frees all phons.

### Uroboros

A ring of `UROBOROS_SIZE` samples.

`samples` - the samples, 16-bit signed.

`head` - where the next sample is written. Only the PhonMaster moves it.

`tail` - where the next sample is read. Only the reader moves it. The head must never reach the tail.

#### Functions

`write(sample)` - writes a sample, -1 to 1, at the head.

## Audio

`bleeps` - the retro sounds, an array of `Bleep` in the order of `Sound`.

`blops` - the modern sounds, an array of `Blop` in the order of `Sound`. A sound without a recording is empty.
