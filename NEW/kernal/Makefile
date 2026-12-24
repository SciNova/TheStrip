CXX = g++
CXXFLAGS = -std=c++17

ROOT = ..
BUILD = $(ROOT)/build

OBJS = \
	$(BUILD)/kernal/Executable.o \
	$(BUILD)/kernal/Uroboros.o \
	$(BUILD)/kernal/Phon.o \
	$(BUILD)/kernal/PhonMaster.o \
	$(BUILD)/kernal/adsr.o \
	$(BUILD)/kernal/button.o \
	$(BUILD)/kernal/input.o \
	$(BUILD)/kernal/kernal.o \
	$(BUILD)/kernal/vca.o \
	$(BUILD)/kernal/vcf.o \
	$(BUILD)/kernal/vco.o

all: $(BUILD)/kernal.a

$(BUILD)/kernal/Executable.o: Executable.cpp PhonMaster.h Uroboros.h config.h Phon.h adsr.h vco.h ../programs/Bleep.h ../programs/Blop.h vca.h vcf.h kernal.h Executable.h ../programs/Command.h ../programs/Program.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c Executable.cpp -o $(BUILD)/kernal/Executable.o

$(BUILD)/kernal/Uroboros.o: Uroboros.cpp Uroboros.h config.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c Uroboros.cpp -o $(BUILD)/kernal/Uroboros.o

$(BUILD)/kernal/Phon.o: Phon.cpp Phon.h adsr.h vco.h ../programs/Bleep.h ../programs/Blop.h vca.h vcf.h config.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c Phon.cpp -o $(BUILD)/kernal/Phon.o

$(BUILD)/kernal/PhonMaster.o: PhonMaster.cpp PhonMaster.h Uroboros.h config.h Phon.h adsr.h vco.h ../programs/Bleep.h ../programs/Blop.h vca.h vcf.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c PhonMaster.cpp -o $(BUILD)/kernal/PhonMaster.o

$(BUILD)/kernal/adsr.o: adsr.cpp adsr.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c adsr.cpp -o $(BUILD)/kernal/adsr.o

$(BUILD)/kernal/button.o: button.cpp button.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c button.cpp -o $(BUILD)/kernal/button.o

$(BUILD)/kernal/input.o: input.cpp input.h button.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c input.cpp -o $(BUILD)/kernal/input.o

$(BUILD)/kernal/kernal.o: kernal.cpp PhonMaster.h Uroboros.h config.h Phon.h adsr.h vco.h ../programs/Bleep.h ../programs/Blop.h vca.h vcf.h kernal.h Executable.h ../programs/Command.h ../programs/Program.h input.h button.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c kernal.cpp -o $(BUILD)/kernal/kernal.o

$(BUILD)/kernal/vca.o: vca.cpp vca.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c vca.cpp -o $(BUILD)/kernal/vca.o

$(BUILD)/kernal/vcf.o: vcf.cpp vcf.h vco.h config.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c vcf.cpp -o $(BUILD)/kernal/vcf.o

$(BUILD)/kernal/vco.o: vco.cpp vco.h kernal.h ../programs/Command.h config.h ../programs/Program.h Executable.h
	mkdir -p $(BUILD)/kernal
	$(CXX) $(CXXFLAGS) -c vco.cpp -o $(BUILD)/kernal/vco.o

$(BUILD)/kernal.a: $(OBJS)
	$(AR) rcs $(BUILD)/kernal.a $(OBJS)

clean:
	rm -rf $(BUILD)/kernal $(BUILD)/kernal.a

.PHONY: all clean
