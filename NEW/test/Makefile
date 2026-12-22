CC = gcc
CFLAGS = -std=c11 -I../kernal -I../platform/host

ROOT = ..
BUILD = $(ROOT)/build/test

all: $(BUILD)/vco-test $(BUILD)/vco-check $(BUILD)/kernal-test-clock $(BUILD)/kernal-test-state $(BUILD)/sd-test

$(BUILD)/vco-test: vco-test.c ../kernal/vco.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) vco-test.c ../kernal/vco.c -lm -o $@

$(BUILD)/vco-check: vco-check.c ../kernal/vco.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) vco-check.c ../kernal/vco.c -lm -o $@

$(BUILD)/kernal-test-clock: kernal-test-clock.c ../kernal/kernal.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) kernal-test-clock.c ../kernal/kernal.c -lm -o $@

$(BUILD)/kernal-test-state: kernal-test-state.c ../kernal/kernal.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) kernal-test-state.c ../kernal/kernal.c -lm -o $@

$(BUILD)/sd-test: sd-test.c ../platform/host/sd.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) sd-test.c ../platform/host/sd.c -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
