BUILD = build

.PHONY: core library host wasm clean

core: $(BUILD)/core.a

$(BUILD)/core.a: $(BUILD)/kernal.o $(BUILD)/audio.o
	ar rcs $@ $^

$(BUILD)/kernal.o: kernal.c kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -I. -c kernal.c -o $@

$(BUILD)/audio.o: audio.c audio.h kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -I. -c audio.c -o $@

library: $(BUILD)/library.a

$(BUILD)/library.a: $(BUILD)/library.o
	ar rcs $@ $^

$(BUILD)/library.o: library.h audio.h CROWD_CHEERING.h CROWD_BOOING.h
	mkdir -p $(BUILD)
	gcc -Wall -I. -x c -c library.h -o $@

host: $(BUILD)/host

$(BUILD)/host: host/main.c $(BUILD)/core.a $(BUILD)/library.a
	gcc -Wall -I. host/main.c $(BUILD)/core.a $(BUILD)/library.a -lm -o $@

wasm: wasm/main.js

wasm/main.js: wasm/main.c kernal.c audio.c kernal.h audio.h library.h
	emcc wasm/main.c kernal.c audio.c -I. -x c library.h -o wasm/main.js

clean:
	rm -rf $(BUILD) wasm/main.js wasm/main.wasm
