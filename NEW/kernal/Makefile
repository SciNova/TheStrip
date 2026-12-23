CXX = g++
CXXFLAGS = -std=c++17

CC = gcc
CFLAGS = -std=c11 -I.

ROOT = ..
BUILD = $(ROOT)/build/kernal

OBJS = \
	$(BUILD)/Executable.o \
	$(BUILD)/adsr.o \
	$(BUILD)/button.o \
	$(BUILD)/input.o \
	$(BUILD)/kernal.o \
	$(BUILD)/vca.o \
	$(BUILD)/vcf.o \
	$(BUILD)/vco.o

C_OBJS = \
	$(BUILD)/c/adsr.o \
	$(BUILD)/c/button.o \
	$(BUILD)/c/input.o \
	$(BUILD)/c/kernal.o \
	$(BUILD)/c/vca.o \
	$(BUILD)/c/vcf.o \
	$(BUILD)/c/vco.o

all: $(BUILD)/kernal.a

$(BUILD)/Executable.o: Executable.cpp Executable.h config.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c Executable.cpp -o $(BUILD)/Executable.o

$(BUILD)/adsr.o: adsr.cpp adsr.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c adsr.cpp -o $(BUILD)/adsr.o

$(BUILD)/button.o: button.cpp button.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c button.cpp -o $(BUILD)/button.o

$(BUILD)/input.o: input.cpp input.h button.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c input.cpp -o $(BUILD)/input.o

$(BUILD)/kernal.o: kernal.cpp kernal.h ../programs/Command.h input.h button.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c kernal.cpp -o $(BUILD)/kernal.o

$(BUILD)/vca.o: vca.cpp vca.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c vca.cpp -o $(BUILD)/vca.o

$(BUILD)/vcf.o: vcf.cpp vcf.h vco.h config.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c vcf.cpp -o $(BUILD)/vcf.o

$(BUILD)/vco.o: vco.cpp vco.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c vco.cpp -o $(BUILD)/vco.o

$(BUILD)/kernal.a: $(OBJS)
	$(AR) rcs $(BUILD)/kernal.a $(OBJS)

$(BUILD)/c/adsr.o: c/adsr.c c/adsr.h c/kernal.h config.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/adsr.c -o $(BUILD)/c/adsr.o

$(BUILD)/c/button.o: c/button.c c/button.h c/kernal.h config.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/button.c -o $(BUILD)/c/button.o

$(BUILD)/c/input.o: c/input.c c/input.h c/button.h c/command.h c/kernal.h config.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/input.c -o $(BUILD)/c/input.o

$(BUILD)/c/kernal.o: c/kernal.c c/kernal.h c/command.h c/input.h c/button.h config.h c/program.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/kernal.c -o $(BUILD)/c/kernal.o

$(BUILD)/c/vca.o: c/vca.c c/vca.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/vca.c -o $(BUILD)/c/vca.o

$(BUILD)/c/vcf.o: c/vcf.c c/vcf.h c/vco.h config.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/vcf.c -o $(BUILD)/c/vcf.o

$(BUILD)/c/vco.o: c/vco.c c/vco.h c/kernal.h config.h
	mkdir -p $(BUILD)/c
	$(CC) $(CFLAGS) -c c/vco.c -o $(BUILD)/c/vco.o

$(BUILD)/c/kernal.a: $(C_OBJS)
	$(AR) rcs $(BUILD)/c/kernal.a $(C_OBJS)

clean:
	rm -rf $(BUILD)

.PHONY: all clean
