KERNAL = ../../kernal
APPS = ../../apps

ROOT = ../..
BUILD = $(ROOT)/build/wasm

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

KERNAL_C_SRCS = $(KERNAL)/adsr.c $(KERNAL)/button.c $(KERNAL)/input.c $(KERNAL)/kernal.c $(KERNAL)/vca.c $(KERNAL)/vcf.c $(KERNAL)/vco.c

APP_SRCS = $(APPS)/App.cpp $(APPS)/MoodLight/MoodLight.cpp

INC = -I$(KERNAL) -I$(KERNAL)/cpp -I$(APPS) -I$(APPS)/MoodLight -I. -DHAS_WIRED_PADS

all: $(BUILD)/app.js

$(BUILD)/app.js:
	mkdir -p $(BUILD)
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd /host/STRIP/TheStrip/NEW/platform/wasm && em++ -std=c++17 app.cpp $(KERNAL_C_SRCS) $(APP_SRCS) $(INC) -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(BUILD)/app.js"

clean:
	rm -rf $(BUILD)

.PHONY: all clean
