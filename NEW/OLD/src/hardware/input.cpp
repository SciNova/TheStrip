#include "input.hpp"

#ifdef HAS_WIRED_PADS

Pad hostPad;
Pad guestPad;

void Pad::init() {
	*this = Pad();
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
