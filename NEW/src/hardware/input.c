#include "input.h"

#ifdef HAS_WIRED_PADS

struct Pad hostPad;
struct Pad guestPad;

void pad_init(struct Pad *pad) {
	*pad = (struct Pad){0};
}

#endif

#ifdef HAS_BLE

struct BlePad hostBlePad;
struct BlePad guestBlePad;

#endif

#ifdef HAS_IR

struct IrRemote irRemote;

#endif

#ifdef HAS_CANBUS

struct CanbusConverter canbusConverter;

#endif
