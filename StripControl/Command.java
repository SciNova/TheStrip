package net.scinova.stripcontrol;

// The Strip's wire protocol values, matching the kernal's Command enum
// (programs/Command.h) byte-for-byte.
public class Command {
	public static final int A_PRESS = 0x01;
	public static final int A_RELEASE = 0x02;
	public static final int A = 0x01;

	public static final int B_PRESS = 0x03;
	public static final int B_RELEASE = 0x04;
	public static final int B = 0x03;

	public static final int C_PRESS = 0x05;
	public static final int C_RELEASE = 0x06;
	public static final int C = 0x05;

	public static final int D_PRESS = 0x07;
	public static final int D_RELEASE = 0x08;
	public static final int D = 0x07;

	public static final int X_PRESS = 0x09;
	public static final int X_RELEASE = 0x0A;
	public static final int X = 0x09;

	public static final int Y_PRESS = 0x0B;
	public static final int Y_RELEASE = 0x0C;
	public static final int Y = 0x0B;

	public static final int Z_PRESS = 0x0D;
	public static final int Z_RELEASE = 0x0E;
	public static final int Z = 0x0D;

	public static final int W_PRESS = 0x0F;
	public static final int W_RELEASE = 0x10;
	public static final int W = 0x0F;

	public static final int FIRE_PRESS = 0x11;
	public static final int FIRE_RELEASE = 0x12;
	public static final int FIRE = 0x11;

	public static final int FIRE2_PRESS = 0x13;
	public static final int FIRE2_RELEASE = 0x14;
	public static final int FIRE2 = 0x13;

	public static final int UP_PRESS = 0x15;
	public static final int UP_RELEASE = 0x16;
	public static final int UP = 0x15;

	public static final int DOWN_PRESS = 0x17;
	public static final int DOWN_RELEASE = 0x18;
	public static final int DOWN = 0x17;

	public static final int LEFT_PRESS = 0x19;
	public static final int LEFT_RELEASE = 0x1A;
	public static final int LEFT = 0x19;

	public static final int RIGHT_PRESS = 0x1B;
	public static final int RIGHT_RELEASE = 0x1C;
	public static final int RIGHT = 0x1B;

	public static final int ENCODER_LEFT = 0x1D;
	public static final int ENCODER_RIGHT = 0x1E;
	public static final int ENCODER2_LEFT = 0x1F;
	public static final int ENCODER2_RIGHT = 0x20;

	public static final int JOYSTICK_X = 0x21;
	public static final int JOYSTICK_Y = 0x22;

	public static final int ACCELERATION = 0x23;
	public static final int ROTATIONAL_SPEED = 0x24;
	public static final int MAGNETIC_FIELD = 0x25;
	public static final int LOCATION = 0x26;
	public static final int BAROMETRIC_PRESSURE = 0x27;
	public static final int TEMPERATURE = 0x28;
	public static final int HUMIDITY = 0x29;

	public static final int CAN_BRAKE = 0x2A;
	public static final int CAN_TURN_LEFT = 0x2B;
	public static final int CAN_TURN_RIGHT = 0x2C;

	public static final int FIRMWARE_START = 0x2D;
	public static final int FIRMWARE_DATA = 0x2E;
	public static final int FIRMWARE_END = 0x2F;

	public static final int CUSTOMIZE = 0x30;

	public static final int PREV_SHORT_PRESS = 0xE8;
	public static final int PREV_LONG_PRESS = 0xE9;
	public static final int NEXT_SHORT_PRESS = 0xEA;
	public static final int NEXT_LONG_PRESS = 0xEB;
	public static final int BT_BLE_SHORT_PRESS = 0xEC;
	public static final int BT_BLE_LONG_PRESS = 0xED;
	public static final int PLAY_PAUSE_PRESS = 0xEE;
	public static final int MENU_SHORT_PRESS = 0xEF;
	public static final int MENU_LONG_PRESS = 0xF0;
	public static final int POWER_SHORT_PRESS = 0xF1;
	public static final int POWER_LONG_PRESS = 0xF2;
}
