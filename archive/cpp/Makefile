HEADERS := $(shell find core -name '*.h' | sort)
SOURCES := $(shell find core -name '*.cpp' ! -iname '*test*' | sort) main.cpp
DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

.PHONY: host wasm clean

host: $(SOURCES) $(HEADERS)
	mkdir -p build
	g++ -std=c++17 -I. $(SOURCES) -o build/host

wasm: $(SOURCES) $(HEADERS)
	mkdir -p build
	python3 $(DEVLAB) $(CONTAINER) login "mkdir -p /host/STRIP/TheStrip/cpp/build && source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/cpp && em++ -std=c++17 -I. $(SOURCES) -o build/wasm.js"

clean:
	rm -rf build
