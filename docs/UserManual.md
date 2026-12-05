# User Manual

The RGB Strip is a programmable RGB LED system that functions as an ambient light, a one-dimensional gaming display, and a reactive output for sensor‑driven applications. It can be controlled by a game controller, a browser, native mobile app, or IR remote.

* Power: 5V DC USB-C socket
* Bluetooth Low Energy: 5.3 / 5.2 / 5.0 / 4.2 (legacy)
* Bluetooth Audio: 5.3 / 4.2 (legacy)
* IR remote: NEC/Samsung, RC5/RC6, Sony SIRC

### System modes

* `OFF` — The system is off and the LEDs are dark.
* `MENU` — The LEDs are on, displaying the game selection.
* `GAME` — The LEDs are on, displaying the active game.

### Game buttons

Game buttons respond on press.

* **A, B, C, D** - primary buttons
* **X, Y, Z, W** - secondary buttons
* **UP, DOWN, LEFT, RIGHT** - directional buttons
* **FIRE, FIRE2** - action buttons

### System buttons

System buttons behave differently depending on how long they are held.

* A **press** (less than 5 seconds) triggers its action when the button is released.
* A **press and hold** (5 seconds or more) triggers its action at the 5-second mark, while the button is still held. Releasing after that has no additional effect.

**Power** — Turns the system on and off; a press and hold resets the system.

**Menu** — Displays the game selection menu; a press and hold clears the game.

**Play/Pause** — Starts and pauses the current game; a press and hold cycles the audio theme in `MENU` mode, or mutes the audio in `GAME` mode.

**BT/BLE** — Pairs the controller with a strip, or pairs the strip with a Bluetooth audio device. The button label (BT, BLE, or BT/BLE) indicates which functions are available on the model.

| Button | Multi-game console | Single-app (mains) | Single-app (battery) |
|---|---|---|---|
| Power | Required | Absent | Optional |
| Menu | Required | Absent | Absent |
| Play/Pause | Required | Absent | Absent |
| BT/BLE | Optional | Optional | Optional |

### Power

When connected to power, the system starts in `OFF` mode.

A press of the **Power** button turns the system on, entering `MENU` mode, or resuming the loaded game in `GAME` mode if one was in progress.

A press of the **Power** button while in `MENU` or `GAME` mode turns the system off, returning to `OFF` mode; a loaded game is preserved.

A press and hold of the **Power** button resets the system.

### Audio

* **Buzzer** — built into the strip.
* **Phone socket** — a line-out for headphones or a wired speaker.
* **Bluetooth** — a paired Bluetooth speaker or headphones.

Audio comes in two themes, **retro** (synthesized) and **cool** (sampled). The buzzer always plays the retro theme. The phone socket and Bluetooth play whichever theme is selected.

In `MENU` mode, a press and hold of the **Play/Pause** button cycles through **cool**, **retro**, and **muted**.

During a game, a press and hold of the **Play/Pause** button mutes or unmutes the audio.

### Pairing controller with strip

If no strip is paired, a press and hold of the **BT/BLE** button pairs with the first available strip. Once paired, the button switches to controlling audio.

To pair with a different strip, the paired strip is first put into `OFF` mode; a press and hold of the **BT/BLE** button then connects to the next available strip.

### Pairing strip with Bluetooth audio

While a strip is paired and in `MENU` or `GAME` mode, a press of the **BT/BLE** button connects the strip to the next available Bluetooth audio source. A press and hold disconnects from the current audio source.

### Game control

In `MENU` mode, the directional buttons browse the games, and a press of **FIRE** or **FIRE2** selects one.

During a game, a press of the **Menu** button enters `MENU` mode and pauses the game. A second press returns to the paused game.

To switch games, the **Menu** button enters `MENU` mode; browsing to another game and pressing **FIRE** or **FIRE2** starts it. If neither is pressed, the **Menu** button simply returns to the current game.

A press and hold of the **Menu** button clears the current game; the menu is then displayed with no game loaded.

### Corner cases

In `OFF` mode, a press of **Play/Pause**, **Menu**, or **BT/BLE** does nothing.

In `OFF` mode, a press and hold of **Menu** does nothing.

If no strip is paired, a press of **BT/BLE** does nothing. Only a press and hold initiates pairing.

If the strip is not connected to an audio device, a press and hold of **BT/BLE** does nothing.

In `MENU` mode with no game loaded, a press and hold of **Menu** does nothing, as there is no game to clear.
