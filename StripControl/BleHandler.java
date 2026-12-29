package net.scinova.stripcontrol;

import android.bluetooth.BluetoothGatt;
import android.content.Context;

// Owns the BLE central connection to a Strip: scanning, connecting, reading Identity,
// writing Command/Action. Doesn't care whether the Strip is real hardware or simulated.
public class BleHandler {
	public interface Listener {
		void onScanning();
		void onConnected(String stripName);
		void onDisconnected();
	}

	private final Context context;
	private final Listener listener;
	private BluetoothGatt gatt;

	public BleHandler(Context context, Listener listener) {
		this.context = context;
		this.listener = listener;
	}

	public void scanAndConnect() {
	}

	public void sendAction(byte action) {
	}

	public void disconnect() {
	}
}
