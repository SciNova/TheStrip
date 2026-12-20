export class Command {
	static A_PRESS = 0x01;
	static A_RELEASE = 0x02;
	static A = 0x01;

	static B_PRESS = 0x03;
	static B_RELEASE = 0x04;
	static B = 0x03;

	static C_PRESS = 0x05;
	static C_RELEASE = 0x06;
	static C = 0x05;

	static D_PRESS = 0x07;
	static D_RELEASE = 0x08;
	static D = 0x07;

	static X_PRESS = 0x09;
	static X_RELEASE = 0x0A;
	static X = 0x09;

	static Y_PRESS = 0x0B;
	static Y_RELEASE = 0x0C;
	static Y = 0x0B;

	static Z_PRESS = 0x0D;
	static Z_RELEASE = 0x0E;
	static Z = 0x0D;

	static W_PRESS = 0x0F;
	static W_RELEASE = 0x10;
	static W = 0x0F;

	static FIRE_PRESS = 0x11;
	static FIRE_RELEASE = 0x12;
	static FIRE = 0x11;

	static FIRE2_PRESS = 0x13;
	static FIRE2_RELEASE = 0x14;
	static FIRE2 = 0x13;

	static UP_PRESS = 0x15;
	static UP_RELEASE = 0x16;
	static UP = 0x15;

	static DOWN_PRESS = 0x17;
	static DOWN_RELEASE = 0x18;
	static DOWN = 0x17;

	static LEFT_PRESS = 0x19;
	static LEFT_RELEASE = 0x1A;
	static LEFT = 0x19;

	static RIGHT_PRESS = 0x1B;
	static RIGHT_RELEASE = 0x1C;
	static RIGHT = 0x1B;

	static ENCODER_LEFT = 0x1D;
	static ENCODER_RIGHT = 0x1E;
	static ENCODER2_LEFT = 0x1F;
	static ENCODER2_RIGHT = 0x20;

	static JOYSTICK_X = 0x21;
	static JOYSTICK_Y = 0x22;

	static ACCELERATION = 0x23;
	static ROTATIONAL_SPEED = 0x24;
	static MAGNETIC_FIELD = 0x25;
	static LOCATION = 0x26;
	static BAROMETRIC_PRESSURE = 0x27;
	static TEMPERATURE = 0x28;
	static HUMIDITY = 0x29;

	static CAN_BRAKE = 0x2A;
	static CAN_TURN_LEFT = 0x2B;
	static CAN_TURN_RIGHT = 0x2C;

	static FIRMWARE_START = 0x2D;
	static FIRMWARE_DATA = 0x2E;
	static FIRMWARE_END = 0x2F;

	static CUSTOMIZE = 0x30;

	static PREV_PRESS = 0xE8;
	static PREV_RELEASE = 0xE9;
	static PREV_HOLD = 0xEA;
	static PREV_HOLDRELEASE = 0xEB;
	static NEXT_PRESS = 0xEC;
	static NEXT_RELEASE = 0xED;
	static NEXT_HOLD = 0xEE;
	static NEXT_HOLDRELEASE = 0xEF;
	static BT_PRESS = 0xF0;
	static BT_RELEASE = 0xF1;
	static BT_HOLD = 0xF2;
	static BT_HOLDRELEASE = 0xF3;
	static PAUSE_PRESS = 0xF4;
	static PAUSE_RELEASE = 0xF5;
	static PAUSE_HOLD = 0xF6;
	static PAUSE_HOLDRELEASE = 0xF7;
	static MENU_PRESS = 0xF8;
	static MENU_RELEASE = 0xF9;
	static MENU_HOLD = 0xFA;
	static MENU_HOLDRELEASE = 0xFB;
	static POWER_PRESS = 0xFC;
	static POWER_RELEASE = 0xFD;
	static POWER_HOLD = 0xFE;
	static POWER_HOLDRELEASE = 0xFF;
}
