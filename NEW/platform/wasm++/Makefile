KERNAL = ../../kernal
APPS = ../../apps

ROOT = ../..
BUILD = $(ROOT)/build/wasm++

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

KERNAL_CPP_SRCS = $(KERNAL)/cpp/adsr.cpp $(KERNAL)/cpp/button.cpp $(KERNAL)/cpp/input.cpp $(KERNAL)/cpp/kernal.cpp $(KERNAL)/cpp/vca.cpp $(KERNAL)/cpp/vcf.cpp $(KERNAL)/cpp/vco.cpp

APP_SRCS = $(APPS)/App.cpp $(APPS)/MoodLight/MoodLight.cpp

INC_CPP = -I$(KERNAL) -I$(KERNAL)/cpp -I$(APPS) -I$(APPS)/MoodLight -I. -DHAS_WIRED_PADS

all: $(BUILD)/app.js

$(BUILD)/app.js:
	mkdir -p $(BUILD)
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/NEW/platform/wasm++ && em++ -std=c++17 app.cpp $(KERNAL_CPP_SRCS) $(APP_SRCS) $(INC_CPP) -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(BUILD)/app.js"

clean:
	rm -rf $(BUILD)

.PHONY: all clean
