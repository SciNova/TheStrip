#include "input.h"

#include "kernal.h"

#ifdef HAS_WIRED_PADS

Pad hostPad(0);
Pad guestPad(1);

void Pad::init() {
	*this = Pad(id);
}

void Pad::loop() {
	ButtonEvent event;

	event = buttonA.process((pinsIn >> BUTTON_A) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::A_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::A_RELEASE);

	event = buttonB.process((pinsIn >> BUTTON_B) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::B_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::B_RELEASE);

	event = buttonC.process((pinsIn >> BUTTON_C) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::C_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::C_RELEASE);

	event = buttonD.process((pinsIn >> BUTTON_D) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::D_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::D_RELEASE);

	event = buttonX.process((pinsIn >> BUTTON_X) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::X_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::X_RELEASE);

	event = buttonY.process((pinsIn >> BUTTON_Y) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::Y_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::Y_RELEASE);

	event = buttonZ.process((pinsIn >> BUTTON_Z) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::Z_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::Z_RELEASE);

	event = buttonW.process((pinsIn >> BUTTON_W) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::W_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::W_RELEASE);

	event = fireButton.process((pinsIn >> BUTTON_FIRE) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::FIRE_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::FIRE_RELEASE);

	event = fire2Button.process((pinsIn >> BUTTON_FIRE2) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::FIRE2_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::FIRE2_RELEASE);

	event = upButton.process((pinsIn >> BUTTON_UP) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::UP_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::UP_RELEASE);

	event = downButton.process((pinsIn >> BUTTON_DOWN) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::DOWN_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::DOWN_RELEASE);

	event = leftButton.process((pinsIn >> BUTTON_LEFT) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::LEFT_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::LEFT_RELEASE);

	event = rightButton.process((pinsIn >> BUTTON_RIGHT) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::RIGHT_PRESS);
	else if (event == ButtonEvent::RELEASE || event == ButtonEvent::HOLDRELEASE) kernal.command(id, Command::RIGHT_RELEASE);

	event = powerButton.process((pinsIn >> BUTTON_POWER) & 1);
	if (event == ButtonEvent::RELEASE) kernal.command(id, Command::POWER_SHORT_PRESS);
	else if (event == ButtonEvent::HOLD) kernal.command(id, Command::POWER_LONG_PRESS);

	event = menuButton.process((pinsIn >> BUTTON_MENU) & 1);
	if (event == ButtonEvent::RELEASE) kernal.command(id, Command::MENU_SHORT_PRESS);
	else if (event == ButtonEvent::HOLD) kernal.command(id, Command::MENU_LONG_PRESS);

	event = playPauseButton.process((pinsIn >> BUTTON_PLAY_PAUSE) & 1);
	if (event == ButtonEvent::PRESS) kernal.command(id, Command::PLAY_PAUSE_PRESS);

	event = btBleButton.process((pinsIn >> BUTTON_BT) & 1);
	if (event == ButtonEvent::RELEASE) kernal.command(id, Command::BT_BLE_SHORT_PRESS);
	else if (event == ButtonEvent::HOLD) kernal.command(id, Command::BT_BLE_LONG_PRESS);

	event = nextButton.process((pinsIn >> BUTTON_NEXT) & 1);
	if (event == ButtonEvent::RELEASE) kernal.command(id, Command::NEXT_SHORT_PRESS);
	else if (event == ButtonEvent::HOLD) kernal.command(id, Command::NEXT_LONG_PRESS);

	event = prevButton.process((pinsIn >> BUTTON_PREV) & 1);
	if (event == ButtonEvent::RELEASE) kernal.command(id, Command::PREV_SHORT_PRESS);
	else if (event == ButtonEvent::HOLD) kernal.command(id, Command::PREV_LONG_PRESS);
}

#endif

#ifdef HAS_BLE

BlePad hostBlePad;
BlePad guestBlePad;

#endif

#ifdef HAS_IR

IrRemote irRemote;

#endif

#ifdef HAS_CANBUS

CanbusConverter canbusConverter;

#endif
