CXX = g++
CXXFLAGS = -std=c++17

ROOT = ..
BUILD = $(ROOT)/build/audio

all: $(ROOT)/build/bleeps.a $(ROOT)/build/blops.a

$(BUILD)/crowd_cheering.h: crowd_cheering.wav wav2data.py ../kernal/py/config.py
	mkdir -p $(BUILD)
	cd $(BUILD) && python3 $(CURDIR)/wav2data.py $(CURDIR)/crowd_cheering.wav

$(BUILD)/crowd_booing.h: crowd_booing.wav wav2data.py ../kernal/py/config.py
	mkdir -p $(BUILD)
	cd $(BUILD) && python3 $(CURDIR)/wav2data.py $(CURDIR)/crowd_booing.wav

$(BUILD)/bleeps.o: bleeps.cpp bleeps.h ../programs/Bleep.h ../kernal/adsr.h ../kernal/vco.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c bleeps.cpp -o $(BUILD)/bleeps.o

$(BUILD)/blops.o: blops.cpp blops.h ../programs/Blop.h $(BUILD)/crowd_cheering.h $(BUILD)/crowd_booing.h
	$(CXX) $(CXXFLAGS) -Wno-narrowing -I$(BUILD) -c blops.cpp -o $(BUILD)/blops.o

$(ROOT)/build/bleeps.a: $(BUILD)/bleeps.o
	$(AR) rcs $(ROOT)/build/bleeps.a $(BUILD)/bleeps.o

$(ROOT)/build/blops.a: $(BUILD)/blops.o
	$(AR) rcs $(ROOT)/build/blops.a $(BUILD)/blops.o

clean:
	rm -rf $(BUILD) $(ROOT)/build/bleeps.a $(ROOT)/build/blops.a

.PHONY: all clean
