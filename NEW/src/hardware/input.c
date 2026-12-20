#include "input.h"

#include "command.h"
#include "kernal.h"

#ifdef HAS_WIRED_PADS

struct Pad host_pad;
struct Pad guest_pad;

void pad_init(struct Pad *pad) {
	*pad = (struct Pad){0};
}

void pad_loop(struct Pad *pad) {
	enum ButtonEvent event;

	event = button_process(&pad->button_a, (pad->pins_in >> BUTTON_A) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_A_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_A_RELEASE);

	event = button_process(&pad->button_b, (pad->pins_in >> BUTTON_B) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_B_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_B_RELEASE);

	event = button_process(&pad->button_c, (pad->pins_in >> BUTTON_C) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_C_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_C_RELEASE);

	event = button_process(&pad->button_d, (pad->pins_in >> BUTTON_D) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_D_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_D_RELEASE);

	event = button_process(&pad->button_x, (pad->pins_in >> BUTTON_X) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_X_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_X_RELEASE);

	event = button_process(&pad->button_y, (pad->pins_in >> BUTTON_Y) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_Y_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_Y_RELEASE);

	event = button_process(&pad->button_z, (pad->pins_in >> BUTTON_Z) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_Z_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_Z_RELEASE);

	event = button_process(&pad->button_w, (pad->pins_in >> BUTTON_W) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_W_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_W_RELEASE);

	event = button_process(&pad->fire_button, (pad->pins_in >> BUTTON_FIRE) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_FIRE_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_FIRE_RELEASE);

	event = button_process(&pad->fire2_button, (pad->pins_in >> BUTTON_FIRE2) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_FIRE2_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_FIRE2_RELEASE);

	event = button_process(&pad->up_button, (pad->pins_in >> BUTTON_UP) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_UP_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_UP_RELEASE);

	event = button_process(&pad->down_button, (pad->pins_in >> BUTTON_DOWN) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_DOWN_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_DOWN_RELEASE);

	event = button_process(&pad->left_button, (pad->pins_in >> BUTTON_LEFT) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_LEFT_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_LEFT_RELEASE);

	event = button_process(&pad->right_button, (pad->pins_in >> BUTTON_RIGHT) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_RIGHT_PRESS);
	else if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_RIGHT_RELEASE);

	event = button_process(&pad->power_button, (pad->pins_in >> BUTTON_POWER) & 1);
	if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_POWER_SHORT_PRESS);
	else if (event == BUTTON_EVENT_HOLD)
		kernal_command(COMMAND_POWER_LONG_PRESS);

	event = button_process(&pad->menu_button, (pad->pins_in >> BUTTON_MENU) & 1);
	if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_MENU_SHORT_PRESS);
	else if (event == BUTTON_EVENT_HOLD)
		kernal_command(COMMAND_MENU_LONG_PRESS);

	event = button_process(&pad->play_pause_button, (pad->pins_in >> BUTTON_PLAY_PAUSE) & 1);
	if (event == BUTTON_EVENT_PRESS)
		kernal_command(COMMAND_PLAY_PAUSE_PRESS);

	event = button_process(&pad->bt_ble_button, (pad->pins_in >> BUTTON_BT) & 1);
	if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_BT_BLE_SHORT_PRESS);
	else if (event == BUTTON_EVENT_HOLD)
		kernal_command(COMMAND_BT_BLE_LONG_PRESS);

	event = button_process(&pad->next_button, (pad->pins_in >> BUTTON_NEXT) & 1);
	if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_NEXT_SHORT_PRESS);
	else if (event == BUTTON_EVENT_HOLD)
		kernal_command(COMMAND_NEXT_LONG_PRESS);

	event = button_process(&pad->prev_button, (pad->pins_in >> BUTTON_PREV) & 1);
	if (event == BUTTON_EVENT_RELEASE)
		kernal_command(COMMAND_PREV_SHORT_PRESS);
	else if (event == BUTTON_EVENT_HOLD)
		kernal_command(COMMAND_PREV_LONG_PRESS);
}

#endif

#ifdef HAS_BLE

struct BlePad host_ble_pad;
struct BlePad guest_ble_pad;

#endif

#ifdef HAS_IR

struct IrRemote ir_remote;

#endif

#ifdef HAS_CANBUS

struct CanbusConverter canbus_converter;

#endif
