## Kernal

`tck` - The platform's clock, in microseconds.

`time` - the kernal's own clock, in microseconds.

`delta` - The microseconds that passed since the previous loop. It is 0 in the first loop.

`uptime.seconds` - The seconds since the system started.

`uptime.microseconds` - The microseconds within the current second, from 0 to 999999.

`state` - The system's current state.

- `OFF` - the system is powered off.
- `MENU` - the menu is active.
- `APP` - an app is active.

## Application

`app.time` - the app's own clock, in microseconds.

`app.delta` - the microseconds that passed since the app's previous loop.

#### Functions

`init()` - sets up the starting state.

`loop()` - advances the clock.


## Audio

### WaveformType

- `NONE` - silence.
- `SINUS` - a sine wave.
- `SQUARE` - a square wave.
- `SAWTOOTH` - a sawtooth wave.
- `NOISE` - random noise.

### VCO

`frequency` - the frequency to generate, in Hz.

`waveform` - which shape to generate.

`control` - the modulation signal, -1 to 1.

`amount` - the modulation depth, 0 to 1.

`audio_out` - the generated sample, -1 to 1.

`phase_` - internal state.

#### Functions

`render()` - advances the oscillator by one sample.

### VCF

`audio_in` - the signal to filter.

`cutoff` - the cutoff frequency, in Hz.

`resonance` - the peak at the cutoff, 0 to 1.

`control` - the modulation signal for cutoff, -1 to 1.

`amount` - the modulation depth, 0 to 1.

`audio_out` - the filtered sample.

`lp_` - internal state.

`bp_` - internal state.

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

`start` - when the envelope began, in kernal time.

`duration` - total length before release; 0 holds until release() is called.

`attack` - the attack length, in microseconds.

`decay` - the decay length, in microseconds.

`sustain` - the sustain level, 0 to 1.

`release` - the release length, in microseconds.

`audio_out` - the shaped sample.

#### Functions

`render()` - advances the envelope by one sample.

`release()` - ends the hold, starting the release.

## GFX

### Pixel

`dummy` - unused.

`r` - red, 0-255.

`g` - green, 0-255.

`b` - blue, 0-255.

### Strip

`pixels` - the color of each LED.

`resolution` - the number of LEDs in use.

`time` - when the strip was last updated, in kernal time.

