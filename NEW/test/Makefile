CXX = g++
CXXFLAGS = -std=c++17

CC = gcc
CFLAGS = -std=c11 -I../platform/host

ROOT = ..
BUILD = $(ROOT)/build/test

all: $(BUILD)/vco-test $(BUILD)/vco-check $(BUILD)/kernal-test-clock $(BUILD)/kernal-test-state $(BUILD)/sd-test

$(BUILD)/vco-test: vco-test.cpp ../kernal/vco.cpp ../kernal/vco.h ../kernal/kernal.h ../programs/Command.h ../kernal/config.h ../programs/Program.h ../kernal/Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) vco-test.cpp ../kernal/vco.cpp -lm -o $@

$(BUILD)/vco-check: vco-check.cpp ../kernal/vco.cpp ../kernal/vco.h ../kernal/kernal.h ../programs/Command.h ../kernal/config.h ../programs/Program.h ../kernal/Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) vco-check.cpp ../kernal/vco.cpp -lm -o $@

$(BUILD)/kernal-test-clock: kernal-test-clock.cpp ../kernal/kernal.cpp ../kernal/PhonMaster.cpp ../kernal/Phon.cpp ../kernal/Uroboros.cpp ../kernal/adsr.cpp ../kernal/vca.cpp ../kernal/vcf.cpp ../kernal/vco.cpp ../kernal/kernal.h ../programs/Command.h ../kernal/input.h ../kernal/button.h ../kernal/config.h ../programs/Program.h ../kernal/Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) kernal-test-clock.cpp ../kernal/kernal.cpp ../kernal/PhonMaster.cpp ../kernal/Phon.cpp ../kernal/Uroboros.cpp ../kernal/adsr.cpp ../kernal/vca.cpp ../kernal/vcf.cpp ../kernal/vco.cpp -lm -o $@

$(BUILD)/kernal-test-state: kernal-test-state.cpp ../kernal/kernal.cpp ../kernal/PhonMaster.cpp ../kernal/Phon.cpp ../kernal/Uroboros.cpp ../kernal/adsr.cpp ../kernal/vca.cpp ../kernal/vcf.cpp ../kernal/vco.cpp ../kernal/Executable.cpp ../programs/Bleep.h ../programs/Blop.h ../kernal/adsr.h ../kernal/vco.h ../kernal/kernal.h ../programs/Command.h ../kernal/input.h ../kernal/button.h ../kernal/config.h ../programs/Program.h ../kernal/Executable.h
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) kernal-test-state.cpp ../kernal/kernal.cpp ../kernal/PhonMaster.cpp ../kernal/Phon.cpp ../kernal/Uroboros.cpp ../kernal/adsr.cpp ../kernal/vca.cpp ../kernal/vcf.cpp ../kernal/vco.cpp ../kernal/Executable.cpp -lm -o $@

$(BUILD)/sd-test: sd-test.c ../platform/host/sd.c
	mkdir -p $(BUILD)
	$(CC) $(CFLAGS) sd-test.c ../platform/host/sd.c -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
