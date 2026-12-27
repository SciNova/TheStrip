BUILD = build
CORE_SOURCES = sd.c audio.c sys.c
CORE_OBJECTS = $(CORE_SOURCES:%.c=$(BUILD)/%.o)
HEADERS = sd.h audio.h sys.h

.PHONY: all core audio test clean

all: $(BUILD)/main

core: $(BUILD)/core.a

$(BUILD)/core.a: $(CORE_OBJECTS)
	ar rcs $@ $^

$(BUILD)/%.o: %.c $(HEADERS)
	mkdir -p $(BUILD)
	gcc -Wall -I. -c $< -o $@

$(BUILD)/main: main.c $(BUILD)/core.a $(HEADERS)
	gcc -Wall -I. main.c $(BUILD)/core.a -o $@

$(BUILD)/test_sd: tests/sd.c $(BUILD)/core.a $(HEADERS)
	gcc -Wall -I. tests/sd.c $(BUILD)/core.a -o $@

audio:
	python wav2h.py *.wav

test: $(BUILD)/test_sd
	rm -rf $(BUILD)/root
	mkdir -p $(BUILD)/root
	cd $(BUILD)/root && ../test_sd

clean:
	rm -rf $(BUILD)
