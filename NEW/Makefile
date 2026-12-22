.PHONY: all kernal apps host host++ wasm wasm++ esp32 esp32++ uno uno++ stm32 test runtest runcheck clean

all: kernal apps host host++ wasm wasm++ esp32 esp32++ uno uno++ test

kernal:
	$(MAKE) -C kernal

apps:
	$(MAKE) -C apps

host:
	$(MAKE) -C platform/host

host++:
	$(MAKE) -C platform/host++

wasm:
	$(MAKE) -C platform/wasm

wasm++:
	$(MAKE) -C platform/wasm++

esp32:
	$(MAKE) -C platform/mcu/esp32

esp32++:
	$(MAKE) -C platform/mcu/esp32++

uno:
	$(MAKE) -C platform/mcu/uno

uno++:
	$(MAKE) -C platform/mcu/uno++

stm32:
	$(MAKE) -C platform/mcu/stm32

test:
	$(MAKE) -C test

runtest: test
	build/test/vco-test
	build/test/kernal-test-clock
	build/test/kernal-test-state
	build/test/sd-test

runcheck: test
	build/test/vco-check

clean:
	$(MAKE) -C kernal clean
	$(MAKE) -C apps clean
	$(MAKE) -C platform/host clean
	$(MAKE) -C platform/host++ clean
	$(MAKE) -C platform/wasm clean
	$(MAKE) -C platform/wasm++ clean
	$(MAKE) -C platform/mcu/esp32 clean
	$(MAKE) -C platform/mcu/esp32++ clean
	$(MAKE) -C platform/mcu/uno clean
	$(MAKE) -C platform/mcu/uno++ clean
	$(MAKE) -C platform/mcu/stm32 clean
	$(MAKE) -C test clean
