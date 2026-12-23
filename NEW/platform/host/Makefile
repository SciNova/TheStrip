USE_CCACHE ?= 1
ifeq ($(USE_CCACHE),1)
CXX = ccache g++
CC = ccache gcc
else
CXX = g++
CC = gcc
endif
CXXFLAGS = -std=c++17
CFLAGS = -std=c11

KERNAL = ../../kernal
PROGRAMS = ../../programs
ROOT = ../..

BUILD = $(ROOT)/build/host

all: $(BUILD)/app

$(ROOT)/build/kernal/kernal.a:
	$(MAKE) -C $(KERNAL)

$(ROOT)/build/programs/MoodLight.a:
	$(MAKE) -C $(PROGRAMS)

$(BUILD)/app.o: app.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c app.cpp -o $@ -I$(KERNAL) -I$(PROGRAMS) -I$(PROGRAMS)/MoodLight

$(BUILD)/sd.o: sd.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c sd.c -o $@

$(BUILD)/app: $(BUILD)/app.o $(BUILD)/sd.o $(ROOT)/build/programs/MoodLight.a $(ROOT)/build/kernal/kernal.a
	$(CXX) $(CXXFLAGS) $(BUILD)/app.o $(BUILD)/sd.o $(ROOT)/build/programs/MoodLight.a $(ROOT)/build/kernal/kernal.a -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
