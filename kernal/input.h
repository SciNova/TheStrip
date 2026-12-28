#ifndef INPUT_H
#define INPUT_H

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

class Pad {
public:
	uint8_t id;          // 0 for the home pad, 1 for the guest pad
	uint32_t pinsIn = 0;
	Button buttonA;
	Button buttonB;
	Button buttonC;
	Button buttonD;
	Button buttonX;
	Button buttonY;
	Button buttonZ;
	Button buttonW;
	Button fireButton;
	Button fire2Button;
	Button upButton;
	Button downButton;
	Button leftButton;
	Button rightButton;
	Button powerButton;
	Button menuButton;
	Button playPauseButton;
	Button btBleButton;
	Button nextButton;
	Button prevButton;

	Pad(uint8_t id) {
		this->id = id;
	}

	void init();
	void loop();
};

extern Pad hostPad;
extern Pad guestPad;

#endif

#ifdef HAS_BLE

class BlePad {
};

extern BlePad hostBlePad;
extern BlePad guestBlePad;

#endif

#ifdef HAS_IR

class IrRemote {
};

extern IrRemote irRemote;

#endif

#ifdef HAS_CANBUS

class CanbusConverter {
};

extern CanbusConverter canbusConverter;

#endif

#endif
