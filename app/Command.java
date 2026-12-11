package net.scinova.stripapp;

// The Strip's wire protocol values, matching TheStrip's own Command enum
// (js/system.js, python/system.py) byte-for-byte.
public class Command {
	public static final int A_PRESS = 0x01;
	public static final int A_RELEASE = 0x02;
	public static final int B_PRESS = 0x03;
	public static final int B_RELEASE = 0x04;
	public static final int C_PRESS = 0x05;
	public static final int C_RELEASE = 0x06;
	public static final int D_PRESS = 0x07;
	public static final int D_RELEASE = 0x08;

	public static final int FIRE_PRESS = 0x11;
	public static final int FIRE_RELEASE = 0x12;
	public static final int FIRE2_PRESS = 0x13;
	public static final int FIRE2_RELEASE = 0x14;

	public static final int UP_PRESS = 0x15;
	public static final int UP_RELEASE = 0x16;
	public static final int DOWN_PRESS = 0x17;
	public static final int DOWN_RELEASE = 0x18;
	public static final int LEFT_PRESS = 0x19;
	public static final int LEFT_RELEASE = 0x1A;
	public static final int RIGHT_PRESS = 0x1B;
	public static final int RIGHT_RELEASE = 0x1C;

	public static final int POWER_SHORT_PRESS = 0xFE;
	public static final int POWER_LONG_PRESS = 0xFF;
	public static final int MENU_SHORT_PRESS = 0xFC;
	public static final int MENU_LONG_PRESS = 0xFD;
	public static final int PAUSE_SHORT_PRESS = 0xFA;
	public static final int PAUSE_LONG_PRESS = 0xFB;
	public static final int BT_SHORT_PRESS = 0xF8;
	public static final int BT_LONG_PRESS = 0xF9;
}
