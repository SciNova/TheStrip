package net.scinova.stripapp;

import android.app.Activity;
import android.app.Application;
import android.content.Intent;
import android.os.Build;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;

public class StripApp extends Application {
	public int panel = 0;
	public boolean fullScreen = true;
	// The menu's entries as saved on the Customize screen: checked ids in order,
	// padded with null. null means not customized.
	public Integer[] apps = null;

	// Placeholder: will eventually write the command to the Strip's Action characteristic.
	public int handleAction(int command) {
		return command;
	}

	// Wires the nav bar every screen includes at its top.
	public void wireNav(Activity screen) {
		wireNavButton(screen, R.id.button_pad, PadScreen.class);
		wireNavButton(screen, R.id.button_customize, CustomizeScreen.class);
		wireNavButton(screen, R.id.button_update, UpdateScreen.class);
		screen.findViewById(R.id.button_fullscreen).setOnClickListener(v -> {
			fullScreen = !fullScreen;
			applyFullScreen(screen);
		});
	}

	private void wireNavButton(Activity screen, int id, Class<? extends Activity> target) {
		View button = screen.findViewById(id);
		if (screen.getClass() == target) {
			button.setEnabled(false);
			return;
		}
		button.setOnClickListener(v -> {
			Intent intent = new Intent(screen, target);
			intent.addFlags(Intent.FLAG_ACTIVITY_REORDER_TO_FRONT);
			screen.startActivity(intent);
		});
	}

	public void applyFullScreen(Activity screen) {
		Window window = screen.getWindow();
		if (Build.VERSION.SDK_INT < Build.VERSION_CODES.R) {
			window.getDecorView().setSystemUiVisibility(fullScreen
				? View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
					| View.SYSTEM_UI_FLAG_LAYOUT_STABLE
					| View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
					| View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
					| View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
					| View.SYSTEM_UI_FLAG_FULLSCREEN
				: 0);
			return;
		}
		window.setDecorFitsSystemWindows(!fullScreen);
		WindowInsetsController controller = window.getInsetsController();
		if (controller == null) return;
		int bars = WindowInsets.Type.statusBars() | WindowInsets.Type.navigationBars();
		if (fullScreen) {
			controller.hide(bars);
			controller.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
		} else {
			controller.show(bars);
		}
	}
}
