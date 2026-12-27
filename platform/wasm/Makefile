KERNAL = ../../kernal
PROGRAMS = ../../programs

ROOT = ../..
BUILD = $(ROOT)/build/wasm

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13
# this folder as the container sees it (the host's home is mounted at /host)
CONTAINER_DIR = /host$(patsubst $(HOME)%,%,$(CURDIR))

KERNAL_SRCS = $(KERNAL)/Executable.cpp $(KERNAL)/Uroboros.cpp $(KERNAL)/Phon.cpp $(KERNAL)/PhonMaster.cpp $(KERNAL)/adsr.cpp $(KERNAL)/button.cpp $(KERNAL)/input.cpp $(KERNAL)/kernal.cpp $(KERNAL)/vca.cpp $(KERNAL)/vcf.cpp $(KERNAL)/vco.cpp

PROGRAM_SRCS = $(PROGRAMS)/MoodLight/MoodLight.cpp

INC = -I$(KERNAL) -I$(PROGRAMS) -I$(PROGRAMS)/MoodLight -I. -DHAS_WIRED_PADS

all: $(BUILD)/app.js

$(BUILD)/app.js:
	mkdir -p $(BUILD)
	python3 $(DEVLAB) $(CONTAINER) login "source /root/emsdk/emsdk_env.sh && cd $(CONTAINER_DIR) && em++ -std=c++17 app.cpp $(KERNAL_SRCS) $(PROGRAM_SRCS) $(INC) -s EXPORTED_RUNTIME_METHODS=['ccall','HEAPU8'] -o $(BUILD)/app.js"

clean:
	rm -rf $(BUILD)

.PHONY: all clean
