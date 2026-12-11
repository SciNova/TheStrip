package net.scinova.stripapp;

import android.app.Activity;
import android.os.Bundle;

public class UpdateScreen extends Activity {
	private StripApp app;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.update);

		app = (StripApp) getApplication();
		app.wireNav(this);
	}

	@Override
	protected void onResume() {
		super.onResume();
		app.applyFullScreen(this);
	}
}
