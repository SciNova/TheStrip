package net.scinova.stripcontrol;

import android.app.Activity;
import android.os.Bundle;

public class UpdateScreen extends Activity {
	private StripControl app;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.update);

		app = (StripControl) getApplication();
		app.wireNav(this);
	}

	@Override
	protected void onResume() {
		super.onResume();
		app.applyFullScreen(this);
	}
}
