### Project Chronicle & Architectural Evolution
The Strip project began in January 2026 as a linear 1D RGB LED platform designed to function simultaneously as an ambient lighting fixture and a self-contained gaming console. Over the course of nearly a year of iterative development across Haxe, JavaScript, Python, C, and C++, the system evolved from a rigid, Haxe-transpiled prototype into a modular, resolution-independent engine paired with custom 3D-printable hardware enclosures.
### 1. Core Engine & Architecture Trajectory
 * **From Haxe Transpilation to Native ES Modules and C++:**
   * **Early Foundation (Jan – May 2026):** The engine was initially authored in Haxe (Game.hx / App.hx), compiling down to JavaScript for browser simulation and C++ for microcontrollers. Early architectural constraints—such as Haxe property-export quirks, dropped unused enums, and C++ member-function trampoline overhead—eventually prompted a complete abandonment of Haxe in June 2026.
   * **The "Chainsaw Massacre" Refactor (26 May 2026):** Guided by demoscene minimalism, the monolithic codebase was split into distinct modules (_Audio, _Input, _Game, _Graphics, _System) and separated cleanly into 1D and 2D spatial primitives (World/World2D, BasePlayer1D/BasePlayer2D, Shape/Shape2D).
   * **Multi-Language Convergence (Jun – Nov 2026):** Python (system.py, graphics.py) became the canonical specification for terminal simulation and .px stripshot testing, while C and C++ ports (system.h, graphics.h, hardware-*.h) targeted AVR (ATtiny85, Uno, Mega) and ESP32 microcontrollers. By November 2026, the browser simulator was restructured into clean ES modules under core/ (platform-agnostic logic) and browser/ (DOM/Three.js/Web Audio glue), mirrored by a headless node/ runtime.
 * **Display & Pixel Pipeline:**
   * **Unified Pixel Representation (18 May 2026):** A major early flaw—conflating 0x000000 black with transparency—was eliminated by introducing null (or ARGB alpha) as true transparency across all Shape buffers while keeping the underlying Strip canvas opaque black.
   * **Resolution Independence (24 Nov 2026):** Originally locked to a fixed 120-LED strip, System and all games were refactored to accept arbitrary resolutions (120, 60, 40, 30 pixels). Discrete pixel-art games like Dices and Timer introduced face-vs-buffer math (budgeting layout against 15px faces while allowing 23px rotated buffers to overlap via render-order priority).
   * **Widget System & Smooth Transitions (26 Nov – 8 Dec 2026):** Common UI elements—pre-race countdowns (Semaphore), progress gauges (ProgressBar), and end-of-round banners (Result)—were unified under a Widget base class supporting OFF -> FADE_IN -> ON -> FADE_OUT lifecycles and alpha blending. This same fade state machine was later promoted to SystemState (FADE_IN/FADE_OUT) for smooth power-on/off transitions.
 * **Input & Control Architecture:**
   * **Unified Command Enum (Jun – Nov 2026):** Complex event hierarchies (InputEvent, ButtonEvent, EncoderEvent) were collapsed into flat Command values (A_PRESS, FIRE_PRESS, MENU_LONG_PRESS, PREV_SHORT_PRESS, etc.) processed by a stateless Button(system) edge/hold detector.
   * **System vs. Game Routing:** System buttons (POWER, MENU, PLAY/PAUSE, BT) were separated from gameplay inputs, while PREV_SHORT_PRESS and NEXT_SHORT_PRESS were wired to dual-purpose as menu navigation in MENU mode and secondary actions (such as musical scale switching in Simon) during GAME mode.
### 2. Audio Engine & Tracker Evolution
 * **From WAV Samples to Worklet Synthesis:**
   * Early audio relied on preloaded WAV files via a Sound wrapper, which later expanded to include Synth presets.
   * In November 2026, audio rendering was flattened directly into core/ and moved inside an AudioWorkletProcessor. Rather than relying on Web Audio scheduling nodes, Audio.render() mixes live synths, raw samples, filters, LFOs, and tracker channels sample-by-sample into a pre-allocated buffer, driven by a monotonic sample counter (audio.timestamp).
 * **Format-Agnostic Tracker:**
   * A custom Tracker engine was built to play demoscene module formats directly inside the audio worklet, complete with custom from-scratch binary loaders for ProTracker .mod (with load-time resampling from 8363 Hz) and Scream Tracker 3 .s3m files.
   * Ownership of active Sound and Tracker instances was moved onto individual Game objects (with automatic top-down channel reservation via freeChannels), ensuring clean isolation when switching applications.
### 3. Application & Game Catalog
The software library grew from two launch titles (MoodLight and Stack) to a structured catalog of 18 official apps and games (plus draft prototypes), categorized by GameId:
 * **Ambient, Lighting & Utility Apps (GameId 1–7):**
   * **ColorLight & MoodLight:** Ambient illumination tools supporting continuous hold-to-ramp brightness, color temperature/hue sweeps, and animated plasma/gradient themes (Rainbow, Ocean, Fire). (WhiteLight was later deprecated and removed during the December 2026 catalog cleanup.)
   * **Dices:** Simulates 1 to 5 rolling 3D-projected dice with face-crossing audio ticks and dynamic resolution-based count caps.
   * **Timer:** Rebuilt from StopWatch into a 0–99 minute countdown timer using two rotating digit cubes, a progress bar, and an audible alarm.
   * **Sign & Signaler:** Vehicle and warning-light simulators featuring independent brake/reverse circuits, horn audio, and outward-sweeping turn/hazard indicators.
   * **Clock:** Real-time clock display with mute and fade-dimming controls.
 * **Arcade & 1D-Projected Games (GameId 8–18):**
   * **Core Action & Reflex:** Stack & Stack4 (3- and 4-color bullet defense against an advancing snake), Simon & Simon3 (4- and 3-color musical memory games with unlockable ranks/medals and selectable scales), FlappyBird, Dino (featuring height-to-brightness/width mapping and fisheye shadows), Race (two-player velocity/friction racing with mirror-edge trails), Pacman, Slots (cylindrical 3D-shaded fruit reels), Darts, and Shooters (nine distinct target subclasses with behavioral state machines).
   * **2D-to-1D Perspective Projections:** Cars and Golf (full 2D projectile physics with launch angles, apex-relative drag, and terrain obstacles like sand, lakes, and concrete).
   * **DemoScene:** A multi-stage demoscene visualizer (Fireworks, Aurora Borealis, Copper Bars, Scanner, Reactive Burst, Bouncing Balls) synchronized directly to tracker bar segments.
### 4. Hardware Design, CAD & Tooling Pipelines
 * **Modular Pad Architecture:**
   * The physical hardware evolved into two distinct product lines: **Gen 0** (wired via SPI) and **Gen 1** (wireless BLE), paired with interchangeable modular control surfaces.
   * **Mini Pads (MP-B):** A compact base enclosure housing system buttons, a recessed USB-C port, a 19-pin board-to-board connector, and battery variants (MP-B, MP-B-LI, MP-B-5C for Nokia BL-5C cells), topped with magnetic snap-on panels (MPP-X D-pad/action buttons, MPP-EE dual EC11 rotary encoders).
   * **Arcade Pads (AP-F, AP-ABC, AP-ABCD):** Thicker-walled enclosures fitted with captive 40mm domed arcade pushbuttons in color-coded SKUs.
 * **OpenSCAD & 3MF Snapshot Pipeline:**
   * After initial experiments with hand-rolled Python mesh generation (meshkit.py), all hardware enclosures and buttons were rebuilt in **OpenSCAD** (products/parts/*.scad), resting flat at z = 0 for 3D printing.
   * Using a WebAssembly build of OpenSCAD 2026.11-RC0, parts are exported to multi-material .3mf files with embedded per-triangle colors, rendered to transparent PNG thumbnails via Three.js on an x86_64 Ubuntu VPS (bypassing proot WebGL readback limits), and cataloged in docs/Parts.md.
 * **Headless Recording, Icons & Video Export:**
   * A deterministic Recorder captures seeded input logs ({seed, resolution, recording}) as .rec files.
   * These recordings power both an automated **Menu Icon Pipeline** (node/icon2px.js + python/px2svg.py, generating 60px SVG strip previews for the rotating carousel menu and documentation) and a **Video Export Pipeline** (video/export.mjs, decoupling 120 FPS physics from 30 FPS video capture, rendering offline Web Audio, muxing via ffmpeg, and burning timed captions).
### 5. Recent Trajectory & Open Loose Threads (As of Dec 2026)
 * **Recent Milestones (8–9 Dec 2026):**
   * Completed the rotating carousel menu with a dark-blue MoodLight plasma backdrop, 60px game icon previews, and cubic ease-out transitions.
   * Added Sign and Signaler, converted StopWatch into Timer, generalized Dices to 1–5 cubes, removed WhiteLight, standardized MoodLight casing, and renumbered all GameId values sequentially (1–18) to fix a menu-offset mismatch.
 * **Known Loose Threads & Next Steps:**
   * **Neutral White Gap:** Removing WhiteLight left ColorLight unable to produce pure neutral white (R=G=B) due to its cool-to-warm interpolation curve.
   * **Hardware Modeling:** The reversible N42+ magnetic lock mechanism for the MP-B modular panel interface is finalized in design notes but not yet modeled in OpenSCAD.
   * **Firmware & Analyzer:** On-device ESP32 BLE multi-connection testing, a real-time Goertzel-based Analyzer for audio-reactive visuals, and porting the latest JS games/audio updates back into the cpp/ firmware codebase remain on the roadmap.
