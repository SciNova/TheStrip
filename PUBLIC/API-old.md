
---

---

---





























### DRAFT


typedef struct {
  WaveformType type;
  float duty_cycle;
  bool loop;
  uint8_t *data;
  bool inverted;
  bool mirrored;
} Waveform;

typedef enum {
  EFFECT_NONE,
  EFFECT_VOLUME,
  EFFECT_FREQUENCY,
  EFFECT_DUTY_CYCLE,
  EFFECT_PHASE,
  EFFECT_FILTER,
} EffectType;





# SD

`init()` - The constructor. It is called once.

`loop()` - It is called constantly by the system. It does its work in small slices.

`available` - The SD card is available.

`status` - The result of the last operation. It is one of:

- `NONE` - Nothing yet. The last operation has not finished, or none has run.
- `OK` - The operation succeeded.
- `NOTFOUND` - The file or folder does not exist, or a folder in its path does not.
- `NOTAFOLDER` - A folder was expected, but the path is a file.
- `ISAFOLDER` - A file was expected, but the path is a folder.
- `NOTEMPTY` - The folder is not empty, so it cannot be removed.
- `EXISTS` - Something with that name already exists, such as a file where a folder was requested.
- `INVALIDPATH` - The path is not allowed, such as an empty path, or one that starts with `/` or contains `..`.
- `NOTAVAILABLE` - The SD card is not available.
- `READERROR` - Reading failed.
- `WRITEERROR` - Writing failed.
- `TIMEOUT` - The operation took too long.
- `FULL` - The SD card is full.
- `NOTSUPPORTED` - The SD card cannot do this, and never will.
- `READONLY` - The SD card is protected against writing.

`file` - The current file, the one that `stat`, `read`, `write` and `resize` work on.


# File

`path[32]` - The folder the file is in. It has no leading slash, and it is empty for a file in the root.

`name[32]` - The name of the file or folder, including its extension.

`size` - The size in bytes. It is 0 for a folder.

`mimetype` - What the file is. It is taken from the extension, ignoring case, and it is one of:

- `NONE` - No file. It marks an unused entry, such as those a listing leaves after its last one.
- `FOLDER` - A folder.
- `MP3` - An MP3 audio file.
- `MOD` - A MOD tracker module.
- `S3M` - An S3M tracker module.
- `WAV` - A WAV sound file.
- `JSON` - A JSON data file.
- `ABC` - An ABC music notation file.
- `MID` - A MIDI file.
- `UNKNOWN` - Any other file.

# SD Functions

`list(path, buf, offset, count)` - Lists the files and folders in the folder at the path. It fills buf with up to count entries, starting at the offset.

`make_folder(path)` - Makes a folder.

`remove(path)` - Removes a file or a folder.

`rename(oldpath, newpath)` - Renames or moves a file or a folder.

`stat(path)` - Gets the size and type of the file at the path.

`read(buf, offset, size)` - Reads size bytes from the offset into buf. It returns the number of bytes read.

`write(buf, offset, size)` - Writes size bytes from buf at the offset. It returns the number of bytes written.

`resize(size)` - Changes the size of the file.

# DRAFT





```c
typedef struct {
  char[32] name;
  uint8_t *data;
  File file;
  float progress;
} Sample;

void sample_load(Sample *sample);
void sample_unload(Sample *sample);

```



```c


typedef struct {
  uint32_t duration;
  float volume;
  float atack;
  float decay;
  float sustain;
  float release;
  LFO lfo;
  LFODestination lfoDestination;
  float lfoAmount;
  Filter filter;
} Modulation;


typedef struct {
  Waveform waveform;
  Sample *sample;
  float frequency;
  Modulation modulation;
} Sound;


typedef struct {
  Sound sound;
  //releaseTimestamp;
  //releaseVolume = 0.0;
  float position_;
  //timestamp;
} SoundInstance;



typedef struct {
  Sound sound;
  uint32_t offset;
} SoundEvent;


typedef struct {
  uint8_t length;
  SoundEvent *soundevents;
} Segment;


typedef struct {

} Tracker;


typedef struct {
  uint8_t tempo;
  uint8_t beatsPerMeasure;
  uint8_t beatUnit;
  uint8_t num_channels;
} Track;

typedef struct {
  uint8_t tempo;
  uint8_t beatsPerMeasure;
  uint8_t beatUnit;

} Segment;























typedef struct {
  uint32_t time;
  uint32_t microtime;
} Time;


void time_init(Time time);
void time_update(Time time, uint32_t delta);
uint16_t time_year(Time time);
uint8_t time_month(Time time);
uint8_t time_day(Time time);
uint8_t time_hour(Time time);
uint8_t time_minute(Time time);
uint8_t time_second(Time time);




typedef enum {
  BUTTON_IDLE
  BUTTON_PRESS
  BUTTON_HOLD
} ButtonState;


typedef enum {
  BUTTONEVENT_PRESS
  BUTTONEVENT_RELEASE
  BUTTONEVENT_HOLD
  BUTTONEVENT_RELEASEHOLD
} ButtonEvent;



typedef enum {
  COMMAND_NONE = 0
  COMMAND_A
  COMMAND_A_PRESS
  COMMAND_A_RELEASE
  COMMAND_B
  COMMAND_B_PRESS
  COMMAND_B_RELEASE
  COMMAND_C
  COMMAND_C_PRESS
  COMMAND_C_RELEASE
  COMMAND_D
  COMMAND_D_PRESS
  COMMAND_D_RELEASE
  COMMAND_X
  COMMAND_X_PRESS
  COMMAND_X_RELEASE
  COMMAND_Y
  COMMAND_Y_PRESS
  COMMAND_Y_RELEASE
  COMMAND_Z
  COMMAND_Z_PRESS
  COMMAND_Z_RELEASE
  COMMAND_W
  COMMAND_W_PRESS
  COMMAND_W_RELEASE
  COMMAND_FIRE
  COMMAND_FIRE_PRESS
  COMMAND_FIRE_RELEASE
  COMMAND_FIRE2
  COMMAND_FIRE2_PRESS
  COMMAND_FIRE2_RELEASE
  COMMAND_UP
  COMMAND_UP_PRESS
  COMMAND_UP_RELEASE
  COMMAND_DOWN
  COMMAND_DOWN_PRESS
  COMMAND_DOWN_RELEASE
  COMMAND_LEFT
  COMMAND_LEFT_PRESS
  COMMAND_LEFT_RELEASE
  COMMAND_RIGHT
  COMMAND_RIGHT_PRESS
  COMMAND_RIGHT_RELEASE
  COMMAND_ENCODER_LEFT
  ENCODER_RIGHT
  COMMAND_ENCODER2_LEFT
  COMMAND_ENCODER2_RIGHT
  COMMAND_POWER_SHORT_PRESS
  COMMAND_POWER_LONG_PRESS
  COMMAND_MENU_SHORT_PRESS
  COMMAND_MENU_LONG_PRESS
  COMMAND_PAUSE_SHORT_PRESS
  COMMAND_PAUSE_LONG_PRESS
  COMMAND_BT_SHORT_PRESS
  COMMAND_BT_LONG_PRESS
} Command;





typedef struct {
  uint8_t[32] name;
  Time time;
  uint8_t level;
} Game;


typedef enum {
  SYSTEM_STATE_OFF,
  SYSTEM_STATE_FADE_IN,
  SYSTEM_STATE_MENU,
  SYSTEM_STATE_GAME,
  SYSTEM_STATE_FADE_OUT,
} SystemState;

typedef struct {
  Time rtc;
  Time time;
  uint32_t delta;
  uint8_t resolution;
  SystemState state;
  uint32_t delayTime;
  uint32_t pixels[120];
  uint32_t timestamp;
} System;




typedef enum {
  WAVEFORM_NONE = 0,
  WAVEFORM_SINUS,
  WAVEFORM_SQUARE
  WAVEFORM_SAWTOOTH,
  WAVEFORM_REVERSE_SAWTOOTH,
  WAVEFORM_NOISE,
} Waveform;


typedef struct {
  Waveform waveform;
  float frequency;
  //timestamp_
} LFO;

typedef struct {
  float cutoff;
  float resonance;
  float low_;
  float band_;
} Filter;


Filter_init(Filter *filter);
output Filter_process(Filter *filter, input);

void LFO_init(LFO *lfo);
void LFO_loop(LFO *lfo);





typedef struct {
 uint8_t position;
} Sprite;






typedef enum {
  WIDGET_STATE_OFF;
  WIDGET_STATE_FADE_IN;
  WIDGET_STATE_ON;
  WIDGET_STATE_FADE_OUT;
} WidgetState;

typedef struct {
  uint8_t size_;
  Pixel *pixels_;
  WidgetState state_;
  float alpha_;
  
  float fadeInDuration;
  float fadeOutDuration;
  bool inverted;
  uint8_t location;
} Widget;


widget_init(Widget *widget, size);
widget_free(Widget *widget);

widget_show(Widget *widget);
widget_hide(Widget *widget);
widget_fadeIn(Widget *widget);
widget_fadeOut(Widget *widget);

widget_render(Widget *widget);


typedef struct {
 Widget widget;
  float barRatio;
  Color color;
  Color onColor;
  Color offColor;
  float value;
} ProgressBar;





typedef enum {
  ALIGN_CENTER,
  ALIGN_FORWARD,
  ALIGN_BACKWARD',
} Align;

typedef enum {
  EDGE_MODE_CLIP,
  EDGE_MODE_MIRROR,
  EDGE_MODE_WRAP,
} EdgeMode;

typedef struct {
  float rotation;
  float viewAngle;
  *pixels_;  
} Shape;

Shape_init(Shape *shape, uint8_t size);
Shape_render(Shape *shape, uint8_t position, Align align, EdgeMode edgemode, float scale);






typedef struct {
  float location;
} Player;

typedef struct {
  float x;
  float z;
  float rotation;
} Player2D
















```

# Internal

## Attributes

| Name | Type | Meaning |
|---|---|---|
| `timestamp` | `uint32_t` | last `micros()` reading |

## Functions

| Function | Parameters | Meaning |
|---|---|---|
| `togglePause` | — | pauses the game if it is playing, resumes it if it is paused |
| `toggleMenu` | — | switches between the game and the menu |
| `handleCommand` | `uint8_t pad`, `uint8_t command` | the system's input entry point: handles power, menu and pause commands itself, and passes any other command on to the active game |

# Public

## Attributes

| Name | Type | Meaning |
|---|---|---|
| `rtc_time` | `uint32_t` | local time, in seconds since 2020-01-01 00:00:00 |
| `rtc_microtime` | `uint32_t` | 0–999,999 within the current second |
| `time` | `uint32_t` | uptime: seconds since this power-on or wake |
| `microtime` | `uint32_t` | 0–999,999 within the current uptime second |
| `delta` | `uint32_t` | µs since the previous frame |
| `year` | `uint16_t` | 2020–2156 |
| `month` | `uint8_t` | 1–12 |
| `day` | `uint8_t` | 1–31 |
| `hour` | `uint8_t` | 0–23 |
| `minute` | `uint8_t` | 0–59 |
| `second` | `uint8_t` | 0–59 |
| `delayTime` | `uint32_t` | µs left of the current delay; counts down to 0 |

## Graphics Attributes

| Name | Type | Meaning |
|---|---|---|
| `resolution` | `uint8_t` | number of LEDs in use, 1–120; fixed at startup, default 120 |
| `pixels` | `uint32_t[120]` | the color of each LED, `0x00RRGGBB`; only the first `resolution` entries are used |

## Graphics Functions

| Function | Parameters | Meaning |
|---|---|---|
| `clear` | — | turns off every LED in use |
| `fill` | `uint32_t color` | sets every LED in use to `color` |

## Functions

| Function | Parameters | Meaning |
|---|---|---|
| `delay` | `float duration` | pauses the game's own logic for `duration` seconds, by setting `delayTime` |

## Audio Functions

| Function | Parameters | Meaning |
|---|---|---|
| `play` | `sound` | plays a named synth sound from the enum |
| `playNote` | `note`, `waveform`, `duration`, `attack`, `decay`, `sustain`, `release`, `lfoWaveform`, `lfoFrequency`, `lfoDestination`, `lfoAmount`, `cutoff`, `resonance` | plays a synth sound at a note, with every parameter exposed |
| `playCustom` | `frequency`, `waveform`, `duration`, `attack`, `decay`, `sustain`, `release`, `lfoWaveform`, `lfoFrequency`, `lfoDestination`, `lfoAmount`, `cutoff`, `resonance` | plays a synth sound at a frequency, with every parameter exposed |
| `playSample` | `sample`, `note`, `rate`, `loop`, `duration`, `volume`, `lfoWaveform`, `lfoFrequency`, `lfoDestination`, `lfoAmount`, `cutoff`, `resonance`, `offset` | plays a sample |

## Game Attributes

| Name | Type | Meaning |
|---|---|---|
| `level` | `uint8_t` | current level, counting from 1; 0 means levels are not used, or the game has not started |

## Game Functions

| Function | Parameters | Meaning |
|---|---|---|
| `nextLevel` | — | increases `level` by 1, nothing else |
| `setLevel` | `uint8_t n` | sets `level` to `n`, nothing else |



# Platform API Reference

This is one API, not three. The same classes, fields and functions exist in
JavaScript (`js/`), Python (`python/`) and C++ (`cpp/`), kept in sync by hand
on every change. Names below are given in camelCase (as JS and C++ spell
them); Python spells the same names in snake_case (`handleInput` →
`handle_input`, `nextLevel` → `next_level`) — same name, same shape, same
behaviour either way. Signatures below are written in a neutral, language-
agnostic notation, not any one language's actual syntax.

## Core

### System

```
System
    clock: Clock
    audio: Audio
    strip: Strip
    game: Game | none
    uptime: number
    state: SystemState

    loop()
    togglePause()
    toggleMenu()
    handleCommand(padId: number, event: InputEvent)
```

The owner of the hardware services and the currently active game. `loop()`
advances the clock, and while `state` is `GAME` and the game is playing,
calls the game's own `loop()`. `togglePause()` delegates to the active
game's `togglePause()`. `toggleMenu()` switches `state` between `GAME` and
`MENU`. `handleCommand()` is the system's own input entry point — it handles
power/menu/pause presses itself, and forwards anything else to the active
game's `handleInput()`.

### SystemState

```
SystemState
    STANDBY
    MENU
    GAME
    POWERSAVE
```

### Game

`Game` is the base class every playable title on the strip extends.

`name` — the game's name.

`resolution` — the length of the strip.

`pixels` — the colors written for each LED.

`clear()` — turns off every LED.

`time` — the game's elapsed play time.

`level` — the game's current level.

`levelTime` — elapsed play time of the current level.

`setLevel(n)` — sets the game's level to `n`.

`nextLevel()` — advances the game to the next level.

`playLevel()` — builds the current level and starts play.

`buildStage()` — builds the stage for the current level; empty by default, overridden by games that have levels.

`loop()` — advances the game's time; called once per frame.

`handleInput(pad, command)` — the game's entry point for input, defined only by games that need one.

`delay(duration)` — sets `delayTime` to `duration`, pausing the game's own logic without changing `state`.

`delayTime` — counts down to zero once set by `delay()`; a game checks it to know whether to skip its own logic.


```
Game
    system: System
    pixels: Array<number>
    resolution: number
    audio: Audio
    name: string
    time: number
    levelTime: number
    level: number
    state: GameState

    loop()
    handleInput(padId: number, event: InputEvent)
    buildStage()
    pause()
    play()
    togglePause()
    delay(seconds: number)
    clear()
    setLevel(n: number)
    nextLevel()
    playLevel()
```

The base class every game extends. `pixels` is the same array as
`system.strip.pixels`. `loop()` advances `time`/`levelTime` and counts down
any pending delay; every game overrides it and calls the base version
first. `handleInput()` is the game's own reactive entry point; the base
version does nothing. `buildStage()` (re)builds whatever a level needs; the
base version does nothing, games with levels override it. `delay()` pauses
the game's own logic for a duration without changing `state`. `playLevel()`
calls `buildStage()` if the game has one, resets `levelTime`, and resumes
play.

A game that also declares a `sounds` enum (see **Sound**, below) owns a set
of sounds of its own, in addition to the system's; nothing is required of a
game that doesn't declare one.

### GameState

```
GameState
    PLAY
    PAUSED
    COMPLETED
```

---

## Input

### Command

```
Command
    NONE
    A
    A_PRESS
    A_RELEASE
    B
    B_PRESS
    B_RELEASE
    C
    C_PRESS
    C_RELEASE
    D
    D_PRESS
    D_RELEASE
    X
    X_PRESS
    X_RELEASE
    Y
    Y_PRESS
    Y_RELEASE
    Z
    Z_PRESS
    Z_RELEASE
    W
    W_PRESS
    W_RELEASE
    FIRE
    FIRE_PRESS
    FIRE_RELEASE
    FIRE2
    FIRE2_PRESS
    FIRE2_RELEASE
    UP
    UP_PRESS
    UP_RELEASE
    DOWN
    DOWN_PRESS
    DOWN_RELEASE
    LEFT
    LEFT_PRESS
    LEFT_RELEASE
    RIGHT
    RIGHT_PRESS
    RIGHT_RELEASE
    ENCODER_LEFT
    ENCODER_RIGHT
    ENCODER2_LEFT
    ENCODER2_RIGHT
    POWER_SHORT_PRESS
    POWER_LONG_PRESS
    MENU_SHORT_PRESS
    MENU_LONG_PRESS
    PAUSE_SHORT_PRESS
    PAUSE_LONG_PRESS
    BT_SHORT_PRESS
    BT_LONG_PRESS

isGameButtonPress(command: Command): boolean
```

The complete catalogue of input signals a game can receive. Every
button-like command exists as a `_PRESS`/`_RELEASE` pair; the bare name
(e.g. `Command.A`) is an alias for its `_PRESS` value. `isGameButtonPress()`
tests whether a command is one of the ordinary gameplay button presses, as
opposed to an encoder tick or a system-reserved power/menu/pause/BT press.

### InputEvent

```
InputEvent
    command: Command
    value: number
```

A single input occurrence. `value` is used only by analogue signals; `0`
otherwise.

### Button

```
Button
    state: ButtonState
    pressTimestamp: number
    held: boolean

    process(value: boolean, now: number): ButtonEvent | none
```

Debounced press/hold/release tracking for one physical button. Call
`process()` each tick with the raw signal and the current time; it returns
a `ButtonEvent` on a state transition, or nothing.

### ButtonState

```
ButtonState
    IDLE
    PRESS
    HOLD
```

### ButtonEvent

```
ButtonEvent
    PRESS
    RELEASE
    HOLD
    HOLDRELEASE
```

### Encoder

```
Encoder
    state: EncoderState
    rawQuadState: number
    previousQuadState: number
    clkTimestamp: number
    inputChangeTimestamp: number

    update(clk: boolean, direction: boolean, now: number): EncoderEvent | none
```

Quadrature decoding for one rotary encoder. Call `update()` each tick with
the two raw signal lines and the current time; it returns an `EncoderEvent`
on a detent, or nothing.

### EncoderState

```
EncoderState
    IDLE
    DEBOUNCING
```

### EncoderEvent

```
EncoderEvent
    LEFT
    RIGHT
```

### PcbPanelModel

```
PcbPanelModel
    NONE
    F
    UD
    LR
    LRF
    UDF
    LRUDFF
    ABC
    ABCD
```

The set of physical button-panel variants a `ControlPad` can have attached.
`F` is a single fire button. `UD`/`LR` are two-button direction-only panels.
`LRF`/`UDF` add a fire button to one direction pair. `LRUDFF` has both
direction pairs and two fire buttons. `ABC`/`ABCD` are three- and
four-button colour panels, built to match a specific game's own colour
language (`Stack`'s three colours, `SimonSays`'s four) rather than being
generic.

### ControlPad

```
ControlPad
    system: System
    id: number
    panel: PcbPanel | none
    buttons: Array<Button>
    pressedState: Array<boolean>
    directionButtons: Array<Button>
    directionPressedState: Array<boolean>
    namedButtons: Array<Button>
    namedPressedState: Array<boolean>

    update()
    setButtonPressed(index: number, pressed: boolean)
    setDirectionPressed(index: number, pressed: boolean)
    setNamedButtonPressed(index: number, pressed: boolean)
    poll(now: number)
```

One player's full set of inputs. `directionButtons`/`namedButtons` are
always live, independent of whichever `panel` (if any) is attached — a
panel only ever decides which physical buttons exist to click or wire on
real hardware, never which `Command`s a game can receive;
`UP`/`DOWN`/`LEFT`/`RIGHT`/`FIRE`/`FIRE2` and `A`/`B`/`C`/`D` always work.
`poll()` reads every live button and encoder and forwards the resulting
events to `system.handleCommand()`.

---

## Audio

### Sound

```
Sound
    LEVEL_COMPLETE
    LEVEL_FAIL
    GAME_COMPLETE
    SHOOT
    HIT
    MISS
    GENERATE_ITEM
    TICK
    CHECKPOINT
    SIMONSAYS1
    SIMONSAYS2
    SIMONSAYS3
    SIMONSAYS4
    SIMONSAYS1_ORIGINAL
    SIMONSAYS2_ORIGINAL
    SIMONSAYS3_ORIGINAL
    SIMONSAYS4_ORIGINAL
```

The system's own shared vocabulary of sound events. Every game gets these
for free.

A game with sounds of its own declares a `sounds` enum on its own class,
following the same convention `Sound` itself uses — name the base variant
plainly, number the rest (`CROAK`, `CROAK2`, `CROAK3`). Both are played
through the identical call below; there is no difference between a system
sound and a game's own sound from the game's point of view.

### Audio

```
Audio
    play(sound: Sound | string)
```

The base class does nothing. The browser simulator's implementation
(`SampleAudio`) plays the matching `.wav` file, loading the system set
always and a game's own `sounds` set (if it declares one) once that game is
active.

---

## Colours

### Colors

```
Colors
    RED
    ROYAL_BLUE
    DARK_SLATE_GRAY
    ... (one entry per official CSS colour)
```

One name per official CSS colour (`js/color.js`, mirrored in
`system.py`/`system.h`), plus a small handful of aliases (`OFF`, and the
fruit names `Slots` uses) for names CSS doesn't have. A game should reach
for the closest named colour here rather than a literal hex value.

### Colour functions

```
hsvToRgb(h: number, s: number, v: number): number
balanceColors(color: number): number
correctGamma(color: number): number
```

`hsvToRgb()` converts a hue/saturation/value colour to packed RGB.
`balanceColors()`/`correctGamma()` are hooks for colour correction applied
during rendering; both are currently no-ops.

---

## Timing

### Clock

```
Clock
    time: number
    timestamp: number
    delta: number

    update()
```

`update()` advances `time`/`delta` from the current wall-clock time. Called
once per frame by `System`.

### Strip

```
Strip
    pixels: Array<number>
    length: number

    clear()
```

`clear()` sets every pixel to off.

---

## Graphics

### Shape

```
Shape
    game: Game
    pixels: Array<number | none>
    alignment: Alignment
    rotation: number
    viewAngle: number

    update()
    render(position: number, edge: EdgeMode, scale: number)
```

The rendering primitive: a fixed-size buffer of colours (or none, meaning
transparent), blitted onto `game.pixels` at a given position. `update()`
fills `pixels`; the base version does nothing, every subclass overrides it.
`render()` blits non-empty pixels into `game.pixels` at `position`,
resampling for `scale` and handling the strip's boundaries per `edge`.

### Alignment

```
Alignment
    CENTER
    FORWARD
    BACKWARD
```

How a `Shape`'s buffer sits relative to the position passed to `render()`.
`CENTER` centres it on the position. `FORWARD` extends toward higher
indices. `BACKWARD` extends toward lower indices.

### EdgeMode

```
EdgeMode
    CLIP
    MIRROR
    WRAP
```

How `render()` handles pixels that fall outside the strip. `CLIP` drops
them. `MIRROR` reflects them back in. `WRAP` treats the strip as toroidal.

### Shape2D

```
Shape2D extends Shape
    x: number
    z: number

    collides(z: number, x: number): boolean
```

A `Shape` with a position in a 2D world. `collides()` is a circular
collision test against the shape's own size, respecting the game's
`World2D` wrapping.

### Square / Square2D

```
Square extends Shape
    faces: Array<Array<number | none>>
    invert: boolean

    update()

Square2D extends Shape2D
    faces: Array<Array<number | none>>
    invert: boolean

    update()
```

A shape that looks like a rotating cube's face, used for dice, clock digits
and similar. Built from a set of `faces` (one 1D pattern per face);
`rotation` (inherited from `Shape`) selects which face is showing, blended
with its neighbour as it turns. `invert` flips the forward direction by
180°. `Square2D` additionally carries a 2D position via `Shape2D`. Both
delegate their `update()` to `SquareView`.

### SquareView

```
SquareView
    update(obj: Square | Square2D)    [static]
```

The shared projection math behind `Square`/`Square2D`. Not used directly by
games.

### Camera

```
Camera
    x: number
    z: number
    rotation: number
```

A viewpoint for 2D games, positioned behind the player and used to compute
view-relative angles for `Square2D` rendering.

### BaseWorld / World / World2D

```
BaseWorld

World extends BaseWorld
    size: number
    wraps: boolean

World2D extends BaseWorld
    width: number
    depth: number
    wrapsX: boolean
    wrapsZ: boolean
```

`BaseWorld` is the empty common root for `game.world`. `World` is a 1D
world (`size` in screens). `World2D` is a 2D toroidal world (`width`/`depth`
in screens, wrapping controlled independently per axis).

### BasePlayer / BasePlayer1D / BasePlayer2D

```
BasePlayer
    game: Game

BasePlayer1D extends BasePlayer
    location: number

    distance(location: number): number

BasePlayer2D extends BasePlayer
    x: number
    z: number
    rotation: number

    distance(z: number, x: number): number
    direction(z: number, x: number): number
```

`BasePlayer` is the empty common root. `BasePlayer1D.distance()` returns
the shortest distance to `location`, respecting `World.wraps`.
`BasePlayer2D.distance()` returns Euclidean distance respecting
`World2D`'s wrapping; `direction()` returns the absolute world angle (0–1,
0 = +X, 0.25 = +Z, and so on).
