package net.scinova.stripcontrol;

import android.app.Activity;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.TextView;

public class PadScreen extends Activity {
	private StripControl app;
	private TextView statusText;
	private FrameLayout panelContainer;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.pad);

		app = (StripControl) getApplication();
		app.wireNav(this);
		statusText = findViewById(R.id.status_text);
		panelContainer = findViewById(R.id.panel_container);

		findViewById(R.id.button_orientation).setOnClickListener(v -> toggleOrientation());

		// MP-B's system buttons
		wire(findViewById(R.id.POWER), new Button(null,
			() -> show(Command.POWER_SHORT_PRESS), () -> show(Command.POWER_LONG_PRESS), null));
		wire(findViewById(R.id.BT_BLE), new Button(null,
			() -> show(Command.BT_BLE_SHORT_PRESS), () -> show(Command.BT_BLE_LONG_PRESS), null));
		wire(findViewById(R.id.MENU), new Button(null,
			() -> show(Command.MENU_SHORT_PRESS), () -> show(Command.MENU_LONG_PRESS), null));
		wire(findViewById(R.id.PREV), new Button(null,
			() -> show(Command.PREV_SHORT_PRESS), () -> show(Command.PREV_LONG_PRESS), null));
		wire(findViewById(R.id.NEXT), new Button(null,
			() -> show(Command.NEXT_SHORT_PRESS), () -> show(Command.NEXT_LONG_PRESS), null));
		wire(findViewById(R.id.PLAY_PAUSE), new Button(
			() -> show(Command.PLAY_PAUSE_PRESS), null, null, null));

		// the pad is MP-B above MPP-X; the panel is its second child
		ViewGroup pad = (ViewGroup) panelContainer.getChildAt(0);
		wireButtons(pad.getChildAt(1));
		panelContainer.post(() -> scalePanel(pad));
	}

	@Override
	protected void onResume() {
		super.onResume();
		app.applyFullScreen(this);
	}

	private void toggleOrientation() {
		boolean landscape = getResources().getConfiguration().orientation == Configuration.ORIENTATION_LANDSCAPE;
		setRequestedOrientation(landscape
			? ActivityInfo.SCREEN_ORIENTATION_PORTRAIT
			: ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE);
	}

	// Each button is a real View wired through the same Button state machine as the
	// system buttons, mapped to its press/release pair of Commands.
	private void wireButtons(View panel) {
		ViewGroup group = (ViewGroup) panel;
		for (int i = 0; i < group.getChildCount(); i++) {
			View child = group.getChildAt(i);
			int press = actionPressCommand(child.getId());
			Button.Handler release = () -> show(press + 1);
			wire(child, new Button(() -> show(press), release, null, release));
		}
	}

	private int actionPressCommand(int id) {
		if (id == R.id.A) return Command.A_PRESS;
		if (id == R.id.B) return Command.B_PRESS;
		if (id == R.id.C) return Command.C_PRESS;
		if (id == R.id.D) return Command.D_PRESS;
		if (id == R.id.FIRE) return Command.FIRE_PRESS;
		if (id == R.id.FIRE2) return Command.FIRE2_PRESS;
		if (id == R.id.UP) return Command.UP_PRESS;
		if (id == R.id.DOWN) return Command.DOWN_PRESS;
		if (id == R.id.LEFT) return Command.LEFT_PRESS;
		if (id == R.id.RIGHT) return Command.RIGHT_PRESS;
		throw new IllegalArgumentException("unknown panel button id");
	}

	// Drives a Button's state machine from raw touch events. A single delayed callback,
	// scheduled only while pressed, lets the hold-duration branch fire without polling.
	private void wire(View view, Button button) {
		Runnable holdCheck = () -> button.process(true, android.os.SystemClock.uptimeMillis());
		view.setOnTouchListener((v, event) -> {
			long now = event.getEventTime();
			switch (event.getAction()) {
				case MotionEvent.ACTION_DOWN:
					button.process(true, now);
					view.postDelayed(holdCheck, Button.HOLD_DURATION);
					return true;
				case MotionEvent.ACTION_UP:
				case MotionEvent.ACTION_CANCEL:
					view.removeCallbacks(holdCheck);
					button.process(false, now);
					return true;
				default:
					return false;
			}
		});
	}

	private void show(int command) {
		statusText.setText(String.format("0x%02X", app.handleAction(command)));
	}

	// Scales the whole pad to fill the available space, preserving its aspect ratio,
	// pivoting from bottom-center so it grows upward from where it's already anchored.
	private void scalePanel(View panel) {
		int designWidth = panel.getWidth();
		int designHeight = panel.getHeight();
		if (designWidth == 0 || designHeight == 0) return;

		float scale = Math.min(
			(float) panelContainer.getWidth() / designWidth,
			(float) panelContainer.getHeight() / designHeight);

		panel.setPivotX(designWidth / 2f);
		panel.setPivotY(designHeight);
		panel.setScaleX(scale);
		panel.setScaleY(scale);
	}
}
