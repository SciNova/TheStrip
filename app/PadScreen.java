package net.scinova.stripapp;

import android.app.Activity;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.os.Bundle;
import android.view.Gravity;
import android.view.LayoutInflater;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.TextView;

public class PadScreen extends Activity {
	// Swappable panels, in cycling order. Encoder panels (EE) aren't generated yet.
	private static final int[] PANELS = {
		R.layout.lrudff, R.layout.abc, R.layout.abcd, R.layout.f,
		R.layout.ud, R.layout.lr, R.layout.lrf, R.layout.udf
	};

	private StripApp app;
	private TextView statusText;
	private FrameLayout panelContainer;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.pad);

		app = (StripApp) getApplication();
		app.wireNav(this);
		statusText = findViewById(R.id.status_text);
		panelContainer = findViewById(R.id.panel_container);

		View buttonPower = findViewById(R.id.button_power);
		View buttonMenu = findViewById(R.id.button_menu);
		View buttonPlayPause = findViewById(R.id.button_play_pause);
		View buttonBtBle = findViewById(R.id.button_bt_ble);
		View buttonOrientation = findViewById(R.id.button_orientation);
		View buttonPanelPrev = findViewById(R.id.button_panel_prev);
		View buttonPanelNext = findViewById(R.id.button_panel_next);

		buttonOrientation.setOnClickListener(v -> toggleOrientation());
		buttonPanelPrev.setOnClickListener(v -> showPanel(app.panel - 1));
		buttonPanelNext.setOnClickListener(v -> showPanel(app.panel + 1));

		wire(buttonPower, new Button(null,
			() -> show(Command.POWER_SHORT_PRESS), () -> show(Command.POWER_LONG_PRESS), null));
		wire(buttonMenu, new Button(null,
			() -> show(Command.MENU_SHORT_PRESS), () -> show(Command.MENU_LONG_PRESS), null));
		wire(buttonPlayPause, new Button(null,
			() -> show(Command.PAUSE_SHORT_PRESS), () -> show(Command.PAUSE_LONG_PRESS), null));
		wire(buttonBtBle, new Button(null,
			() -> show(Command.BT_SHORT_PRESS), () -> show(Command.BT_LONG_PRESS), null));

		showPanel(app.panel);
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

	private void showPanel(int index) {
		app.panel = ((index % PANELS.length) + PANELS.length) % PANELS.length;
		panelContainer.removeAllViews();

		View panel = LayoutInflater.from(this).inflate(PANELS[app.panel], panelContainer, false);
		FrameLayout.LayoutParams params = (FrameLayout.LayoutParams) panel.getLayoutParams();
		params.gravity = Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL;
		panelContainer.addView(panel, params);

		wireButtons(panel);
		panelContainer.post(() -> scalePanel(panel));
	}

	// Each button is a real View wired through the same Button state machine as the
	// system bar's, mapped to its press/release pair of Commands.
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
		if (id == R.id.a) return Command.A_PRESS;
		if (id == R.id.b) return Command.B_PRESS;
		if (id == R.id.c) return Command.C_PRESS;
		if (id == R.id.d) return Command.D_PRESS;
		if (id == R.id.fire) return Command.FIRE_PRESS;
		if (id == R.id.fire2) return Command.FIRE2_PRESS;
		if (id == R.id.up) return Command.UP_PRESS;
		if (id == R.id.down) return Command.DOWN_PRESS;
		if (id == R.id.left) return Command.LEFT_PRESS;
		if (id == R.id.right) return Command.RIGHT_PRESS;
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

	// Scales the whole panel to fill the available space, preserving its aspect ratio,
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
