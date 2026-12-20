# The Strip


[Library](Library.md)

[User Manual](UserManual.md)

[Developer Manual](DeveloperManual.md)

[API](API.md)

[old API](API-old.md)

[Marketing](Marketing.md)

[Parts](Parts.md)

[Future](Future.md)

[Log](../log/index.md)

[History](History.md)

The RGB Strip is a programmable RGB LED system that functions as an ambient light, a one-dimensional gaming display, and a reactive output for sensor‑driven applications. It can be controlled by a game controller, a browser, native mobile app, or IR remote.

### Specs

* Power: 5V DC USB-C socket
* Buzzer — built into the strip.
* Phone socket — a line-out for headphones or a wired speaker.
* Microphone (built‑in) — Voice, clap detection, audio metering.
* Bluetooth Low Energy: 5.3 / 5.2 / 5.0 / 4.2 (legacy)
* Bluetooth Audio: 5.3 / 4.2 (legacy)
* IR remote: NEC/Samsung, RC5/RC6, Sony SIRC


## Strips

| SKU | Name | ID | LEDs | LED Size |
|-----|------|----|------|----------|
| S1 | Strip | 0x10 | 120 | 5 mm |
| S2 | Strip2M | 0x11 | 120 | 5 mm |
| S4 | Strip4M | 0x12 | 120 | 5 mm |
|  | Strip60 | 0x13 | 60 | 5 mm |
|  | StripMini | 0x20 | 120 | 3 mm |
|  | StripMini60 | 0x21 | 60 | 3 mm |



## Mini Pads

A Mini Pad is made of two pieces: a base and a panel. Together they form a handheld wireless game controller for the Strip, with the system buttons (power, Bluetooth, menu navigation, pause) needed to pair and control it.

### Base

#### MP-B

A base with no onboard battery.

#### MP-B-LI

A base with a built-in rechargeable Li-Ion battery.

#### MP-B-5C

A base that takes a swappable BL-5C battery.

### Panels

#### MPP-X

A game panel: a D-pad, four ABCD action buttons, and two fire buttons.

#### MPP-EE

A panel with two rotary encoders, each with a push button.

## Arcade Pads

### AP-F

An arcade pad with one button.

### AP-ABC

An arcade pad with three buttons: red, green, and blue.

### AP-ABCD

An arcade pad with four buttons: red, green, blue, and yellow.



## Configurations

#### Ambient Light System

* Components: One Strip unit
* Setup: Insert a USB‑C power adapter and control via the mobile app.

#### Single‑Player Gaming System

* Components: One Strip unit, one Mini Pad (a Mini Pad Base with a Mini Pad Panel snapped onto it) or one Arcade Pad
* Setup: Pair the pad over BLE.

#### Two‑Player Gaming System

* Components: One Strip unit, two pads (any mix of Mini Pads and Arcade Pads)

#### Tournament Deployment

* Independent Units: Each gaming system operates autonomously.
* Scalability: Multiple complete systems can be deployed side‑by‑side, bowling‑lane style, with Arcade Pads.
* Example (10‑lane setup): 10× Strip4M, 20× Arcade Pads.


## Strip mobile app

Optional BLE companion with three screens: **Pad**, **Customize**, and **Update**.

### Pad

The same buttons as a physical pad, tapped on screen.

### Customize

Chooses which apps and games appear in the strip's menu.

### Update

Updates the strip's firmware.

