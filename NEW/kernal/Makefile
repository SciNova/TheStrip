CC = gcc
CFLAGS = -std=c11

CXX = g++
CXXFLAGS = -std=c++17 -I.

ROOT = ..
BUILD = $(ROOT)/build/kernal

OBJS = \
	$(BUILD)/adsr.o \
	$(BUILD)/button.o \
	$(BUILD)/input.o \
	$(BUILD)/kernal.o \
	$(BUILD)/vca.o \
	$(BUILD)/vcf.o \
	$(BUILD)/vco.o

CPP_OBJS = \
	$(BUILD)/cpp/adsr.o \
	$(BUILD)/cpp/button.o \
	$(BUILD)/cpp/input.o \
	$(BUILD)/cpp/kernal.o \
	$(BUILD)/cpp/vca.o \
	$(BUILD)/cpp/vcf.o \
	$(BUILD)/cpp/vco.o

all: $(BUILD)/kernal.a $(BUILD)/cpp/kernal.a

$(BUILD)/adsr.o: adsr.c adsr.h kernal.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c adsr.c -o $(BUILD)/adsr.o

$(BUILD)/button.o: button.c button.h kernal.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c button.c -o $(BUILD)/button.o

$(BUILD)/input.o: input.c input.h button.h command.h kernal.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c input.c -o $(BUILD)/input.o

$(BUILD)/kernal.o: kernal.c kernal.h command.h input.h button.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c kernal.c -o $(BUILD)/kernal.o

$(BUILD)/vca.o: vca.c vca.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c vca.c -o $(BUILD)/vca.o

$(BUILD)/vcf.o: vcf.c vcf.h vco.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c vcf.c -o $(BUILD)/vcf.o

$(BUILD)/vco.o: vco.c vco.h kernal.h config.h
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c vco.c -o $(BUILD)/vco.o

$(BUILD)/kernal.a: $(OBJS)
	$(AR) rcs $(BUILD)/kernal.a $(OBJS)

$(BUILD)/cpp/adsr.o: cpp/adsr.cpp cpp/adsr.hpp cpp/kernal.hpp cpp/command.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/adsr.cpp -o $(BUILD)/cpp/adsr.o

$(BUILD)/cpp/button.o: cpp/button.cpp cpp/button.hpp cpp/kernal.hpp cpp/command.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/button.cpp -o $(BUILD)/cpp/button.o

$(BUILD)/cpp/input.o: cpp/input.cpp cpp/input.hpp cpp/button.hpp cpp/kernal.hpp cpp/command.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/input.cpp -o $(BUILD)/cpp/input.o

$(BUILD)/cpp/kernal.o: cpp/kernal.cpp cpp/kernal.hpp cpp/command.hpp cpp/input.hpp cpp/button.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/kernal.cpp -o $(BUILD)/cpp/kernal.o

$(BUILD)/cpp/vca.o: cpp/vca.cpp cpp/vca.hpp
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/vca.cpp -o $(BUILD)/cpp/vca.o

$(BUILD)/cpp/vcf.o: cpp/vcf.cpp cpp/vcf.hpp cpp/vco.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/vcf.cpp -o $(BUILD)/cpp/vcf.o

$(BUILD)/cpp/vco.o: cpp/vco.cpp cpp/vco.hpp cpp/kernal.hpp cpp/command.hpp config.h
	mkdir -p $(BUILD)/cpp
	$(CXX) $(CXXFLAGS) -c cpp/vco.cpp -o $(BUILD)/cpp/vco.o

$(BUILD)/cpp/kernal.a: $(CPP_OBJS)
	$(AR) rcs $(BUILD)/cpp/kernal.a $(CPP_OBJS)

clean:
	rm -rf $(BUILD)

.PHONY: all clean
