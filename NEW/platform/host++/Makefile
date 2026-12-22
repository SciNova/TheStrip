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
APPS = ../../apps
HOST = ../host
ROOT = ../..

BUILD = $(ROOT)/build/host++

all: $(BUILD)/app

$(ROOT)/build/kernal/cpp/kernal.a:
	$(MAKE) -C $(KERNAL)

$(ROOT)/build/apps/MoodLight.a:
	$(MAKE) -C $(APPS)

$(BUILD)/app.o: app.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c app.cpp -o $@ -I$(KERNAL) -I$(KERNAL)/cpp -I$(APPS) -I$(APPS)/MoodLight

$(BUILD)/App.o: $(APPS)/App.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $(APPS)/App.cpp -o $@ -I$(KERNAL) -I$(KERNAL)/cpp -I$(APPS)

$(BUILD)/sd.o: $(HOST)/sd.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $(HOST)/sd.c -o $@

$(BUILD)/app: $(BUILD)/app.o $(BUILD)/App.o $(BUILD)/sd.o $(ROOT)/build/kernal/cpp/kernal.a $(ROOT)/build/apps/MoodLight.a
	$(CXX) $(CXXFLAGS) $(BUILD)/app.o $(BUILD)/App.o $(BUILD)/sd.o $(ROOT)/build/kernal/cpp/kernal.a $(ROOT)/build/apps/MoodLight.a -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
