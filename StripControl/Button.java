package net.scinova.stripcontrol;

// Generic press/hold/release state machine, ported from TheStrip's own Button class
// (js/system.js, python/system.py) minus debouncing, which touch events don't need.
// It only emits events; callers decide which of the four handlers they care about.
public class Button {
	public static final long HOLD_DURATION = 1000;

	public interface Handler {
		void run();
	}

	private final Handler onPress;
	private final Handler onRelease;
	private final Handler onHold;
	private final Handler onHoldRelease;

	private boolean pressed = false;
	private boolean held = false;
	private long pressTime = 0;

	public Button(Handler onPress, Handler onRelease, Handler onHold, Handler onHoldRelease) {
		this.onPress = onPress;
		this.onRelease = onRelease;
		this.onHold = onHold;
		this.onHoldRelease = onHoldRelease;
	}

	public void process(boolean value, long now) {
		if (value && !pressed) {
			pressed = true;
			held = false;
			pressTime = now;
			if (onPress != null) onPress.run();
		} else if (!value && pressed) {
			pressed = false;
			if (held) {
				if (onHoldRelease != null) onHoldRelease.run();
			} else {
				if (onRelease != null) onRelease.run();
			}
		} else if (pressed && !held && now - pressTime >= HOLD_DURATION) {
			held = true;
			if (onHold != null) onHold.run();
		}
	}
}
