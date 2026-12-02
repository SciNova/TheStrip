#pragma once

#include "Pad.h"
#include "Button.h"

class WiredPad : public Pad {
public:
	Button* buttons[18];

	WiredPad(System& system, uint8_t id);
};
