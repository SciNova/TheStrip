CXX = g++
CXXFLAGS = -std=c++17 -I. -I../kernal -I../kernal/cpp

ROOT = ..
BUILD = $(ROOT)/build/apps

GAMES := $(patsubst %/,%,$(wildcard */))
GAMES := $(filter-out $(BUILD),$(GAMES))

ARCHIVES := $(patsubst %,$(BUILD)/%.a,$(GAMES))

all: $(ARCHIVES)

define GAME_RULE
$(BUILD)/$(1).o: $(1)/$(1).cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $$< -o $$@

$(BUILD)/$(1).a: $(BUILD)/$(1).o
	ar rcs $$@ $$<
endef

$(foreach g,$(GAMES),$(eval $(call GAME_RULE,$(g))))

clean:
	rm -rf $(BUILD)

.PHONY: all clean
