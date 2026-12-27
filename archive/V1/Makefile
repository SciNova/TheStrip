BUILD = build

.PHONY: kernal wasm mcu clean

kernal: $(BUILD)/kernal.a

$(BUILD)/kernal.a: $(BUILD)/kernal.o
	ar rcs $@ $^

$(BUILD)/kernal.o: kernal.c kernal.h
	mkdir -p $(BUILD)
	gcc -Wall -I. -c kernal.c -o $@

wasm: wasm/main.js

wasm/main.js: wasm/main.c kernal.c kernal.h
	emcc wasm/main.c kernal.c -I. -o wasm/main.js

mcu:

clean:
	rm -rf $(BUILD) wasm/main.js wasm/main.wasm
