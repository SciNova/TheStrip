include ../esp32.mk

ROOT = ../../..
KERNAL = $(ROOT)/kernal
PROGRAMS = $(ROOT)/programs

BUILD = $(ROOT)/build/esp32
# this folder as the container sees it (the host's home is mounted at /host)
SKETCH_DIR = /host$(patsubst $(HOME)%,%,$(CURDIR))
HOST_PREFIX = $(HOME)/DEBIAN-13

DEVLAB = $(HOME)/DevLab/DevLab.py
CONTAINER = DEBIAN-13

XTENSA_BIN = /root/.arduino15/packages/esp32/tools/esp-x32/2601/bin
ESPTOOL = /root/.arduino15/packages/esp32/tools/esptool_py/5.3.1/esptool

USE_CCACHE ?= 1
ifeq ($(USE_CCACHE),1)
CCACHE = ccache
else
CCACHE =
endif

DEFINES = \
	-DF_CPU=240000000L \
	-DARDUINO=10607 \
	-DARDUINO_ESP32_DEV \
	-DARDUINO_ARCH_ESP32 \
	\"-DARDUINO_BOARD=\\\"ESP32_DEV\\\"\" \
	\"-DARDUINO_VARIANT=\\\"esp32\\\"\" \
	-DARDUINO_PARTITION_default \
	\"-DARDUINO_HOST_OS=\\\"linux\\\"\" \
	\"-DARDUINO_FQBN=\\\"esp32:esp32:esp32\\\"\" \
	-DESP32=ESP32 \
	-DCORE_DEBUG_LEVEL=0 \
	-DARDUINO_RUNNING_CORE=1 \
	-DARDUINO_EVENT_RUNNING_CORE=1 \
	-DARDUINO_USB_CDC_ON_BOOT=0

INC = \
	-I. \
	-I$(KERNAL) \
	-I$(PROGRAMS) \
	-I$(PROGRAMS)/MoodLight \
	-DHAS_WIRED_PADS \
	-iprefix $(ESP32_LIBS)/include/ \
	@$(ESP32_LIBS)/flags/includes \
	-I$(ESP32_LIBS)/qio_qspi/include \
	-I$(ESP32_CORE)/cores/esp32 \
	-I$(ESP32_CORE)/variants/esp32

CORE_CPP_SRCS = $(filter %.cpp,$(ESP32_BASE_SRCS))
CORE_C_SRCS = $(filter %.c,$(ESP32_BASE_SRCS))

OWN_CPP_SRCS = \
	esp32.ino \
	$(PROGRAMS)/MoodLight/MoodLight.cpp

CORE_OBJS = $(foreach s,$(CORE_CPP_SRCS) $(CORE_C_SRCS),$(BUILD)/core/$(notdir $(s)).o)
OWN_OBJS = $(foreach s,$(OWN_CPP_SRCS),$(BUILD)/own/$(notdir $(s)).o)

all: $(BUILD)/app.merged.bin

define CORE_CPP_RULE
$(BUILD)/core/$(notdir $(1)).o: $(HOST_PREFIX)$(1)
	@mkdir -p $(BUILD)/core
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(XTENSA_BIN)/xtensa-esp32-elf-g++ -MMD -c @$(ESP32_LIBS)/flags/cpp_flags -w -Os -Werror=return-type $(DEFINES) @$(ESP32_LIBS)/flags/defines $(INC) $(1) -o $$@"
endef
$(foreach s,$(CORE_CPP_SRCS),$(eval $(call CORE_CPP_RULE,$(s))))

define CORE_C_RULE
$(BUILD)/core/$(notdir $(1)).o: $(HOST_PREFIX)$(1)
	@mkdir -p $(BUILD)/core
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(XTENSA_BIN)/xtensa-esp32-elf-gcc -MMD -c @$(ESP32_LIBS)/flags/c_flags -w -Os -Werror=return-type $(DEFINES) @$(ESP32_LIBS)/flags/defines $(INC) $(1) -o $$@"
endef
$(foreach s,$(CORE_C_SRCS),$(eval $(call CORE_C_RULE,$(s))))

define OWN_CPP_RULE
$(BUILD)/own/$(notdir $(1)).o: $(1)
	@mkdir -p $(BUILD)/own
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(CCACHE) $(XTENSA_BIN)/xtensa-esp32-elf-g++ -x c++ -MMD -c @$(ESP32_LIBS)/flags/cpp_flags -w -Os -Werror=return-type $(DEFINES) @$(ESP32_LIBS)/flags/defines $(INC) $(1) -o $$@"
endef
$(foreach s,$(OWN_CPP_SRCS),$(eval $(call OWN_CPP_RULE,$(s))))

$(BUILD)/own/esp32.ino.o: $(KERNAL)/kernal.h $(KERNAL)/input.h $(KERNAL)/button.h $(PROGRAMS)/Command.h $(KERNAL)/config.h $(PROGRAMS)/Program.h $(KERNAL)/Executable.h

$(BUILD)/kernal.a: FORCE
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && make -C $(KERNAL) ../build/esp32/kernal.a BUILD=../build/esp32 CXX='$(CCACHE) $(XTENSA_BIN)/xtensa-esp32-elf-g++' AR='$(XTENSA_BIN)/xtensa-esp32-elf-gcc-ar' CXXFLAGS='-c @$(ESP32_LIBS)/flags/cpp_flags -w -Os -Werror=return-type -DHAS_WIRED_PADS -I.'"

$(BUILD)/core.a: $(CORE_OBJS)
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && rm -f $(BUILD)/core.a && $(XTENSA_BIN)/xtensa-esp32-elf-gcc-ar cr $(BUILD)/core.a $(BUILD)/core/*.o"

$(BUILD)/app.elf: $(BUILD)/core.a $(OWN_OBJS) $(BUILD)/kernal.a
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(XTENSA_BIN)/xtensa-esp32-elf-g++ -Wl,--Map=$(BUILD)/app.map \
		-L$(ESP32_LIBS)/lib -L$(ESP32_LIBS)/ld -L$(ESP32_LIBS)/qio_qspi \
		-Wl,--wrap=esp_panic_handler -Wl,--wrap=esp_bt_mem_release -Wl,--wrap=esp_bt_controller_mem_release \
		-Wl,--wrap=_ZN4chip11DeviceLayer8Internal10ESP32Utils13InitWiFiStackEv \
		-Wl,--wrap=_Z21esp_matter_mem_callocjj -Wl,--wrap=_Z22esp_matter_mem_reallocPvj -Wl,--wrap=_Z19esp_matter_mem_freePv \
		@$(ESP32_LIBS)/flags/ld_flags @$(ESP32_LIBS)/flags/ld_scripts \
		-Wl,--start-group $(OWN_OBJS) $(BUILD)/kernal.a $(BUILD)/core.a @$(ESP32_LIBS)/flags/ld_libs -Wl,--end-group \
		-Wl,-EL -o $(BUILD)/app.elf"

$(BUILD)/app.bin: $(BUILD)/app.elf
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(ESPTOOL) --chip esp32 elf2image --flash-mode dio --flash-freq 80m --flash-size 4MB --elf-sha256-offset 0xb0 -o $(BUILD)/app.bin $(BUILD)/app.elf"

$(BUILD)/bootloader.bin: $(HOST_PREFIX)$(ESP32_LIBS)/bin/bootloader_qio_80m.elf
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(ESPTOOL) --chip esp32 elf2image --flash-mode dio --flash-freq 80m --flash-size 4MB -o $(BUILD)/bootloader.bin $(ESP32_LIBS)/bin/bootloader_qio_80m.elf"

$(BUILD)/partitions.bin: $(HOST_PREFIX)$(ESP32_CORE)/tools/partitions/default.csv
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && python3 $(ESP32_CORE)/tools/gen_esp32part.py -q $(ESP32_CORE)/tools/partitions/default.csv $(BUILD)/partitions.bin"

$(BUILD)/app.merged.bin: $(BUILD)/app.bin $(BUILD)/bootloader.bin $(BUILD)/partitions.bin
	python3 $(DEVLAB) $(CONTAINER) login "cd $(SKETCH_DIR) && $(ESPTOOL) --chip esp32 merge-bin -o $(BUILD)/app.merged.bin --pad-to-size 4MB --flash-mode keep --flash-freq keep --flash-size keep \
		0x1000 $(BUILD)/bootloader.bin 0x8000 $(BUILD)/partitions.bin 0xe000 $(ESP32_CORE)/tools/partitions/boot_app0.bin 0x10000 $(BUILD)/app.bin"

clean:
	rm -rf $(BUILD)

FORCE:

.PHONY: all clean FORCE
