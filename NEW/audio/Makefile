CXX = g++
CXXFLAGS = -std=c++17

ROOT = ..
BUILD = $(ROOT)/build/audio

all: $(BUILD)/audio.a

$(BUILD)/CROWD_CHEERING.h: CROWD_CHEERING.wav wav2data.py ../kernal/py/config.py
	mkdir -p $(BUILD)
	cd $(BUILD) && python3 $(CURDIR)/wav2data.py $(CURDIR)/CROWD_CHEERING.wav

$(BUILD)/CROWD_BOOING.h: CROWD_BOOING.wav wav2data.py ../kernal/py/config.py
	mkdir -p $(BUILD)
	cd $(BUILD) && python3 $(CURDIR)/wav2data.py $(CURDIR)/CROWD_BOOING.wav

$(BUILD)/Audio.o: Audio.cpp Audio.h Audible.h $(BUILD)/CROWD_CHEERING.h $(BUILD)/CROWD_BOOING.h
	$(CXX) $(CXXFLAGS) -Wno-narrowing -I$(BUILD) -c Audio.cpp -o $(BUILD)/Audio.o

$(BUILD)/audio.a: $(BUILD)/Audio.o
	$(AR) rcs $(BUILD)/audio.a $(BUILD)/Audio.o

clean:
	rm -rf $(BUILD)

.PHONY: all clean
