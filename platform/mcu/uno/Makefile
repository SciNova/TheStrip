include ../avr.mk

ROOT = ../../..
KERNAL = $(ROOT)/kernal
PROGRAMS = $(ROOT)/programs

BUILD = $(ROOT)/build/uno
# this folder as the container sees it (the host's home is mounted at /host)
SKETCH_DIR = /host$(patsubst $(HOME)%,%,$(CURDIR))
HOST_PREFIX = $(HOME)/DEBIAN-13

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

USE_CCACHE ?= 1
ifeq ($(USE_CCACHE),1)
CCACHE = ccache
else
CCACHE =
endif

DEFINES = \
	-mmcu=atmega328p \
	-DF_CPU=16000000L \
	-DARDUINO=10607 \
	-DARDUINO_AVR_UNO \
	-DARDUINO_ARCH_AVR \
	-DPOLYPHONY=1 \
	-DUROBOROS_SIZE=32

CXXFLAGS = -c -g -Os -w -std=gnu++11 -fpermissive -fno-exceptions -ffunction-sections -fdata-sections -fno-threadsafe-statics -Wno-error=narrowing -MMD -flto
CFLAGS = -c -g -Os -w -std=gnu11 -ffunction-sections -fdata-sections -MMD -flto -fno-fat-lto-objects
ASFLAGS = -c -g -x assembler-with-cpp -flto -MMD

INC = \
	-I. \
	-I$(KERNAL) \
	-I$(PROGRAMS) \
	-I$(PROGRAMS)/MoodLight \
	-DHAS_WIRED_PADS \
	-I$(AVR_CORE)/cores/arduino \
	-I$(AVR_CORE)/variants/standard

CORE_CPP_SRCS = $(filter %.cpp,$(AVR_BASE_SRCS))
CORE_C_SRCS = $(filter %.c,$(AVR_BASE_SRCS))
CORE_S_SRCS = $(filter %.S,$(AVR_BASE_SRCS))

OWN_CPP_SRCS = \
	uno.ino \
	$(PROGRAMS)/MoodLight/MoodLight.cpp

CORE_OBJS = $(foreach s,$(CORE_CPP_SRCS) $(CORE_C_SRCS) $(CORE_S_SRCS),$(BUILD)/core/$(notdir $(s)).o)
OWN_OBJS = $(foreach s,$(OWN_CPP_SRCS),$(BUILD)/own/$(notdir $(s)).o)

all: $(BUILD)/app.hex

define CORE_CPP_RULE
$(BUILD)/core/$(notdir $(1)).o: $(HOST_PREFIX)$(1)
	@mkdir -p $(BUILD)/core
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(AVR_GCC_BIN)/avr-g++ $(CXXFLAGS) $(DEFINES) $(INC) $(1) -o $$@"
endef
$(foreach s,$(CORE_CPP_SRCS),$(eval $(call CORE_CPP_RULE,$(s))))

define CORE_C_RULE
$(BUILD)/core/$(notdir $(1)).o: $(HOST_PREFIX)$(1)
	@mkdir -p $(BUILD)/core
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(AVR_GCC_BIN)/avr-gcc $(CFLAGS) $(DEFINES) $(INC) $(1) -o $$@"
endef
$(foreach s,$(CORE_C_SRCS),$(eval $(call CORE_C_RULE,$(s))))

define CORE_S_RULE
$(BUILD)/core/$(notdir $(1)).o: $(HOST_PREFIX)$(1)
	@mkdir -p $(BUILD)/core
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(AVR_GCC_BIN)/avr-gcc $(ASFLAGS) $(DEFINES) $(INC) $(1) -o $$@"
endef
$(foreach s,$(CORE_S_SRCS),$(eval $(call CORE_S_RULE,$(s))))

define OWN_CPP_RULE
$(BUILD)/own/$(notdir $(1)).o: $(1)
	@mkdir -p $(BUILD)/own
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(AVR_GCC_BIN)/avr-g++ -include avr-math.h -x c++ $(CXXFLAGS) $(DEFINES) $(INC) $(1) -o $$@"
endef
$(foreach s,$(OWN_CPP_SRCS),$(eval $(call OWN_CPP_RULE,$(s))))

$(BUILD)/own/uno.ino.o: $(KERNAL)/kernal.h $(KERNAL)/input.h $(KERNAL)/button.h $(PROGRAMS)/Command.h $(KERNAL)/config.h $(PROGRAMS)/Program.h $(KERNAL)/Executable.h

$(BUILD)/kernal.a: FORCE
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && make -C $(KERNAL) ../build/uno/kernal.a BUILD=../build/uno CXX='$(CCACHE) $(AVR_GCC_BIN)/avr-g++' AR='$(AVR_GCC_BIN)/avr-gcc-ar' CXXFLAGS='$(CXXFLAGS) $(DEFINES) -DHAS_WIRED_PADS -include ../platform/mcu/uno/avr-math.h'"

$(BUILD)/core.a: $(CORE_OBJS)
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && rm -f $(BUILD)/core.a && $(AVR_GCC_BIN)/avr-gcc-ar cr $(BUILD)/core.a $(BUILD)/core/*.o"

$(BUILD)/app.elf: $(BUILD)/core.a $(OWN_OBJS) $(BUILD)/kernal.a
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(AVR_GCC_BIN)/avr-gcc -w -Os -g -flto -fuse-linker-plugin -Wl,--gc-sections -mmcu=atmega328p -o $(BUILD)/app.elf $(OWN_OBJS) $(BUILD)/kernal.a $(BUILD)/core.a -lm"

$(BUILD)/app.hex: $(BUILD)/app.elf
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(AVR_GCC_BIN)/avr-objcopy -O ihex -j .eeprom --set-section-flags=.eeprom=alloc,load --no-change-warnings --change-section-lma .eeprom=0 $(BUILD)/app.elf $(BUILD)/app.eep && $(AVR_GCC_BIN)/avr-objcopy -O ihex -R .eeprom $(BUILD)/app.elf $(BUILD)/app.hex"

clean:
	rm -rf $(BUILD)

FORCE:

.PHONY: all clean FORCE
