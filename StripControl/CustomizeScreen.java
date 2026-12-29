package net.scinova.stripcontrol;

import android.app.Activity;
import android.os.Bundle;
import android.view.View;
import android.webkit.WebView;
import android.widget.Button;
import android.widget.CheckBox;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.HashMap;
import java.util.Map;

import org.json.JSONArray;
import org.json.JSONObject;

// Chooses which core apps and games appear in the strip's menu, and in what order,
// the same way TheStrip's web Customize page does. The library comes from the repo.
public class CustomizeScreen extends Activity {
	private static final String REPO = "https://raw.githubusercontent.com/SciNova/TheStrip/main/";

	private StripControl app;
	private TextView statusText;
	private LinearLayout list;
	private WebView description;

	private String css = "";
	private int[] defaults;
	private final Map<Integer, String> names = new HashMap<>();
	private final Map<Integer, String> descriptions = new HashMap<>();
	private int openId = -1;

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.customize);

		app = (StripControl) getApplication();
		app.wireNav(this);

		statusText = findViewById(R.id.status_text);
		list = findViewById(R.id.customize_list);
		description = findViewById(R.id.customize_description);

		findViewById(R.id.button_save).setOnClickListener(v -> save());
		findViewById(R.id.button_reset).setOnClickListener(v -> reset());

		new Thread(() -> {
			String json = fetch("library.json");
			String styles = fetch("styles.css");
			runOnUiThread(() -> load(json, styles));
		}).start();
	}

	@Override
	protected void onResume() {
		super.onResume();
		app.applyFullScreen(this);
	}

	// Downloads a file from the repo and keeps a copy; without a connection, the copy is used.
	private String fetch(String name) {
		File cache = new File(getFilesDir(), name);
		try {
			HttpURLConnection connection = (HttpURLConnection) new URL(REPO + name).openConnection();
			connection.setConnectTimeout(10000);
			connection.setReadTimeout(10000);
			try (InputStream in = connection.getInputStream()) {
				byte[] data = readAll(in);
				try (FileOutputStream out = new FileOutputStream(cache)) {
					out.write(data);
				}
				return new String(data, StandardCharsets.UTF_8);
			} finally {
				connection.disconnect();
			}
		} catch (Exception e) {
			try (InputStream in = new FileInputStream(cache)) {
				return new String(readAll(in), StandardCharsets.UTF_8);
			} catch (Exception e2) {
				return null;
			}
		}
	}

	private static byte[] readAll(InputStream in) throws Exception {
		ByteArrayOutputStream out = new ByteArrayOutputStream();
		byte[] buffer = new byte[8192];
		int n;
		while ((n = in.read(buffer)) > 0) {
			out.write(buffer, 0, n);
		}
		return out.toByteArray();
	}

	private void load(String json, String styles) {
		if (json == null) {
			statusText.setText("Library not available");
			return;
		}
		try {
			JSONObject root = new JSONObject(json);
			JSONArray library = root.getJSONArray("library");
			for (int i = 0; i < library.length(); i++) {
				JSONObject entry = library.getJSONObject(i);
				names.put(entry.getInt("id"), entry.getString("name"));
				descriptions.put(entry.getInt("id"), entry.getString("description"));
			}
			JSONArray apps = root.getJSONArray("apps");
			JSONArray games = root.getJSONArray("games");
			defaults = new int[apps.length() + games.length()];
			int index = 0;
			for (int i = 0; i < apps.length(); i++) {
				defaults[index++] = apps.getInt(i);
			}
			for (int i = 0; i < games.length(); i++) {
				defaults[index++] = games.getInt(i);
			}
		} catch (Exception e) {
			statusText.setText("Library not readable");
			return;
		}
		if (styles != null) {
			css = styles;
		}
		statusText.setText("");
		fillList();
	}

	// Saved entries first, in saved order, checked; then the rest, in library order, unchecked.
	private void fillList() {
		list.removeAllViews();
		closeDescription();
		if (app.apps == null) {
			for (int id : defaults) {
				list.addView(makeRow(id, true));
			}
		} else {
			for (Integer id : app.apps) {
				if (id != null && names.containsKey(id)) {
					list.addView(makeRow(id, true));
				}
			}
			for (int id : defaults) {
				if (!isSaved(id)) {
					list.addView(makeRow(id, false));
				}
			}
		}
		updateButtons();
	}

	private boolean isSaved(int id) {
		for (Integer saved : app.apps) {
			if (saved != null && saved == id) return true;
		}
		return false;
	}

	private View makeRow(int id, boolean checked) {
		LinearLayout row = new LinearLayout(this);
		row.setOrientation(LinearLayout.HORIZONTAL);
		row.setTag(id);

		CheckBox select = new CheckBox(this);
		select.setChecked(checked);
		select.setOnCheckedChangeListener((v, isChecked) -> updateButtons());

		Button moveUp = new Button(this);
		moveUp.setText("▲");
		moveUp.setOnClickListener(v -> move(row, -1));

		Button moveDown = new Button(this);
		moveDown.setText("▼");
		moveDown.setOnClickListener(v -> move(row, 1));

		TextView name = new TextView(this);
		name.setText(names.get(id));
		name.setTextSize(18);
		name.setPadding(24, 0, 0, 0);
		name.setOnClickListener(v -> toggleDescription(id));

		row.addView(select);
		row.addView(moveUp);
		row.addView(moveDown);
		row.addView(name, new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.MATCH_PARENT, 1));
		name.setGravity(android.view.Gravity.CENTER_VERTICAL);
		return row;
	}

	private void move(View row, int step) {
		int index = list.indexOfChild(row) + step;
		if (index < 0 || index >= list.getChildCount()) return;
		list.removeView(row);
		list.addView(row, index);
		updateButtons();
	}

	// The last checked entry can't be unchecked: at least one always stays selected.
	private void updateButtons() {
		int count = list.getChildCount();
		int checkedCount = 0;
		for (int i = 0; i < count; i++) {
			if (checkBox(i).isChecked()) checkedCount++;
		}
		for (int i = 0; i < count; i++) {
			LinearLayout row = (LinearLayout) list.getChildAt(i);
			row.getChildAt(1).setEnabled(i > 0);
			row.getChildAt(2).setEnabled(i < count - 1);
			CheckBox select = checkBox(i);
			select.setEnabled(!(select.isChecked() && checkedCount == 1));
		}
	}

	private CheckBox checkBox(int index) {
		return (CheckBox) ((LinearLayout) list.getChildAt(index)).getChildAt(0);
	}

	private void toggleDescription(int id) {
		if (openId == id) {
			closeDescription();
			return;
		}
		openId = id;
		String html = "<!DOCTYPE html><html><head>"
			+ "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
			+ "<style>" + css + "</style></head><body><main>"
			+ descriptions.get(id)
			+ "</main></body></html>";
		description.loadDataWithBaseURL(REPO, html, "text/html", "utf-8", null);
		description.setVisibility(View.VISIBLE);
	}

	private void closeDescription() {
		openId = -1;
		description.setVisibility(View.GONE);
	}

	// Same result as the web page: the checked ids in list order, padded with null.
	// Saving the default (everything, in library order) means not customized.
	private void save() {
		if (defaults == null) return;
		Integer[] result = new Integer[defaults.length];
		int index = 0;
		boolean isDefault = true;
		for (int i = 0; i < list.getChildCount(); i++) {
			int id = (Integer) list.getChildAt(i).getTag();
			if (checkBox(i).isChecked()) {
				result[index++] = id;
			} else {
				isDefault = false;
			}
			if (id != defaults[i]) {
				isDefault = false;
			}
		}
		app.apps = isDefault ? null : result;
		statusText.setText("Saved");
	}

	private void reset() {
		if (defaults == null) return;
		app.apps = null;
		fillList();
		statusText.setText("Reset");
	}
}
