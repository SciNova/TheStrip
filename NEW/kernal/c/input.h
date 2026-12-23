#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

#include "button.h"

#ifdef HAS_WIRED_PADS

enum PadButton {
	BUTTON_A = 0,
	BUTTON_B = 1,
	BUTTON_C = 2,
	BUTTON_D = 3,
	BUTTON_X = 4,
	BUTTON_Y = 5,
	BUTTON_Z = 6,
	BUTTON_W = 7,
	BUTTON_FIRE = 8,
	BUTTON_FIRE2 = 9,
	BUTTON_UP = 10,
	BUTTON_DOWN = 11,
	BUTTON_LEFT = 12,
	BUTTON_RIGHT = 13,
	BUTTON_POWER = 14,
	BUTTON_MENU = 15,
	BUTTON_PLAY_PAUSE = 16,
	BUTTON_BT = 17,
	BUTTON_BT_BLE = 17,
	BUTTON_NEXT = 18,
	BUTTON_PREV = 19,
};

struct Pad {
	uint32_t pins_in;
	Button button_a;
	Button button_b;
	Button button_c;
	Button button_d;
	Button button_x;
	Button button_y;
	Button button_z;
	Button button_w;
	Button fire_button;
	Button fire2_button;
	Button up_button;
	Button down_button;
	Button left_button;
	Button right_button;
	Button power_button;
	Button menu_button;
	Button play_pause_button;
	Button bt_ble_button;
	Button next_button;
	Button prev_button;
};

extern struct Pad host_pad;
extern struct Pad guest_pad;

void pad_init(struct Pad *pad);
void pad_loop(struct Pad *pad);

#endif

#ifdef HAS_BLE

struct BlePad {
	uint8_t dummy;
};

extern struct BlePad host_ble_pad;
extern struct BlePad guest_ble_pad;

#endif

#ifdef HAS_IR

struct IrRemote {
	uint8_t dummy;
};

extern struct IrRemote ir_remote;

#endif

#ifdef HAS_CANBUS

struct CanbusConverter {
	uint8_t dummy;
};

extern struct CanbusConverter canbus_converter;

#endif

#endif
