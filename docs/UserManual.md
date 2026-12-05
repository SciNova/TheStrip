# User Manual

The RGB Strip is a programmable RGB LED system that functions as an ambient light, a one-dimensional gaming display, and a reactive output for sensor‑driven applications. It can be controlled by a game controller, a browser, native mobile app, or IR remote.

* Power: 5V DC USB-C socket
* Bluetooth Low Energy: 5.3 / 5.2 / 5.0 / 4.2 (legacy)
* Bluetooth Audio: 5.3 / 4.2 (legacy)
* IR remote: NEC/Samsung, RC5/RC6, Sony SIRC
* Buzzer — built into the strip.
* Phone socket — a line-out for headphones or a wired speaker.

### Buttons

Available buttons differ by pad and system model.

**System buttons** control system-level functions.

* **POWER** - power button
* **BT/BLE** - pairing button
* **MENU** - menu button
* **PREV** - previous button
* **NEXT** - next button
* **PLAY/PAUSE** - play/pause button

Press and hold: system buttons behave differently depending on how long they are held.

* A **press** (less than 5 seconds) triggers its action when the button is released.
* A **press and hold** (5 seconds or more) triggers its action at the 5-second mark, while the button is still held. Releasing after that has no additional effect.

**Game buttons** are used for play; what each one does depends on the game.

* **A**, **B**, **C**, **D** - primary buttons
* **X**, **Y**, **Z**, **W** - secondary buttons
* **UP**, **DOWN**, **LEFT**, **RIGHT** - directional buttons
* **FIRE**, **FIRE2** - action buttons

### Powering on

Plugged into power, the system starts in `OFF` mode: the LEDs are dark, and the only button that responds is **POWER**.

A press of **POWER** turns the system on. It enters `MENU` mode, showing the game selection to pick from — or, if a game was already loaded, it resumes directly into `GAME` mode, right where it left off.

A press of **POWER** while on returns the system to `OFF` mode; a loaded game is preserved and resumes next time the system is turned on.

A press and hold of **POWER** resets the system.

### Game selection

After the system is turned on and the game selection is showing, the highlighted game is changed with **NEXT**/**PREV**, and started with a press of **PLAY/PAUSE**. Selecting a game that's already loaded resumes it exactly where it was left; selecting a different one starts it fresh.

A press of **PLAY/PAUSE** pauses and resumes the game currently running.

Pressing **POWER** again mid-game continues from the exact same spot. The same is true for **MENU** — stepping into the game selection and then either leaving without picking anything, or picking the same game again, returns to exactly where the game was. Picking a different game instead starts it fresh.

A press and hold of **MENU** means something different depending on where it's pressed: during a game, it restarts that same game from the beginning, in place; in the game selection, with a game loaded behind it, it clears that game instead, leaving nothing to resume.

### Audio themes

Audio comes in two themes, **retro** (synthesized) and **cool** (sampled). The buzzer always plays the retro theme. The phone socket and Bluetooth play whichever theme is selected.

In `MENU` mode, a press and hold of **PLAY/PAUSE** cycles through **cool**, **retro**, and **muted**.

During a game, a press and hold of the **PLAY/PAUSE** button mutes or unmutes the audio.

### Pairing controller with strip

If no strip is paired, a press and hold of the **BT/BLE** button pairs with the first available strip. Once paired, the button switches to controlling audio.

To pair with a different strip, the paired strip is first put into `OFF` mode; a press and hold of **BT/BLE** then connects to the next available strip.

### Pairing strip with Bluetooth audio

While a strip is paired and in `MENU` or `GAME` mode, a press of **BT/BLE** connects the strip to the next available Bluetooth audio source. A press and hold disconnects from the current audio source.

### Corner cases

In `OFF` mode, a press of **PLAY/PAUSE**, **MENU**, or **BT/BLE** does nothing.

In `OFF` mode, a press and hold of **MENU** does nothing.

If no strip is paired, a press of **BT/BLE** does nothing. Only a press and hold initiates pairing.

If the strip is not connected to an audio device, a press and hold of **BT/BLE** does nothing.

In `MENU` mode with no game loaded, a press and hold of **MENU** does nothing, as there is no game to clear.
