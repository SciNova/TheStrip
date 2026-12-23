CXX = g++
CXXFLAGS = -std=c++17 -I. -I../kernal

CC = gcc
CFLAGS = -std=c11 -include stdint.h

ROOT = ..
BUILD = $(ROOT)/build/programs

PROGRAMS := $(patsubst %/,%,$(wildcard */))

ARCHIVES := $(patsubst %,$(BUILD)/%.a,$(PROGRAMS))

WAVS := $(wildcard */*.wav)

BLOPS := $(patsubst %,$(BUILD)/%blops.a,$(sort $(dir $(WAVS))))

all: $(ROOT)/build/programs.a $(BLOPS)

define PROGRAM_RULE
$(BUILD)/$(1).o: $(1)/$(1).cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $$< -o $$@

$(BUILD)/$(1).a: $(BUILD)/$(1).o
	$(AR) rcs $$@ $$<
endef

$(foreach p,$(PROGRAMS),$(eval $(call PROGRAM_RULE,$(p))))

define WAV_RULE
$(BUILD)/$(1).h: $(1).wav ../audio/wav2data.py ../kernal/py/config.py
	mkdir -p $(BUILD)/$(dir $(1))
	cd $(BUILD)/$(dir $(1)) && python3 $(CURDIR)/../audio/wav2data.py $(CURDIR)/$(1).wav

$(BUILD)/$(1).o: $(BUILD)/$(1).h
	$(CC) $(CFLAGS) -x c -c $$< -o $$@

$(BUILD)/$(dir $(1))blops.a: $(BUILD)/$(1).o
endef

$(foreach w,$(WAVS),$(eval $(call WAV_RULE,$(basename $(w)))))

$(BLOPS):
	$(AR) rcs $@ $^

$(ROOT)/build/programs.a: $(ARCHIVES)
	printf 'CREATE $@\n$(patsubst %,ADDLIB %\n,$(ARCHIVES))SAVE\nEND\n' | $(AR) -M

clean:
	rm -rf $(BUILD) $(ROOT)/build/programs.a

.PHONY: all clean
