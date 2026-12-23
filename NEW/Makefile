.PHONY: all kernal programs audio host wasm esp32 uno stm32 wokwi test runtest runcheck clean

all: kernal programs audio host wasm esp32 uno test

kernal:
	$(MAKE) -C kernal

programs:
	$(MAKE) -C programs

audio:
	$(MAKE) -C audio

host:
	$(MAKE) -C platform/host

wasm:
	$(MAKE) -C platform/wasm

esp32:
	$(MAKE) -C platform/mcu/esp32

uno:
	$(MAKE) -C platform/mcu/uno

stm32:
	$(MAKE) -C platform/mcu/stm32

wokwi:
	$(MAKE) -C platform/wokwi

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
	$(MAKE) -C programs clean
	$(MAKE) -C audio clean
	$(MAKE) -C platform/host clean
	$(MAKE) -C platform/wasm clean
	$(MAKE) -C platform/mcu/esp32 clean
	$(MAKE) -C platform/mcu/uno clean
	$(MAKE) -C platform/mcu/stm32 clean
	$(MAKE) -C test clean
