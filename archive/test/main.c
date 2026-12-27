#include "sys.h"

int main() {
	sys_init();
	for (;;) {
		sys_tick();
	}
}
