include ../stm32.mk

ROOT = ../../..
KERNAL = $(ROOT)/kernal
PROGRAMS = $(ROOT)/programs

BUILD = $(ROOT)/build/stm32

HOST = root@reubeninstitute.duckdns.org
REMOTE_DIR = /root/TheStrip-stm32

STM32_TOOLS = /root/.arduino15/packages/STMicroelectronics/tools
STM32_VARIANT = $(STM32_CORE)/variants/STM32WBxx/WB35C(C-E)UxA_WB55C(C-E-G)U

MCU = -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb

DEFINES = \
	-DVECT_TAB_OFFSET=0x0 \
	-DUSE_HAL_DRIVER \
	-DUSE_FULL_LL_DRIVER \
	-DEXTENDED_PIN_MODE \
	-DSTM32WBxx \
	-DARDUINO=10607 \
	-DARDUINO_GENERIC \
	-DARDUINO_WEACT_WB55CGU6 \
	-DARDUINO_ARCH_STM32 \
	'-DBOARD_NAME="WEACT_WB55CGU6"' \
	'-DVARIANT_H="variant_WEACT_WB55CGU6.h"' \
	-DSTM32WB55xx \
	-DHAL_UART_MODULE_ENABLED

CXXFLAGS = -c -Os -DNDEBUG -w -std=gnu++17 -ffunction-sections -fdata-sections -fno-threadsafe-statics --param max-inline-insns-single=500 -fno-rtti -fno-exceptions -fno-use-cxa-atexit -MMD
CFLAGS = -c -Os -DNDEBUG -w -std=gnu17 -ffunction-sections -fdata-sections --param max-inline-insns-single=500 -MMD
ASFLAGS = -c -x assembler-with-cpp

INC = \
	-I. \
	-I$(KERNAL) \
	-I$(PROGRAMS) \
	-I$(PROGRAMS)/MoodLight \
	-DHAS_WIRED_PADS \
	-I$(STM32_CORE)/cores/arduino/avr \
	-I$(STM32_CORE)/cores/arduino/stm32 \
	-I$(STM32_CORE)/cores/arduino/api/deprecated \
	-I$(STM32_CORE)/cores/arduino/api/deprecated-avr-comp \
	-I$(STM32_CORE)/libraries/SrcWrapper/inc \
	-I$(STM32_CORE)/libraries/SrcWrapper/inc/LL \
	-I$(STM32_CORE)/system/Drivers/STM32WBxx_HAL_Driver/Inc \
	-I$(STM32_CORE)/system/Drivers/STM32WBxx_HAL_Driver/Src \
	-I$(STM32_CORE)/system/STM32WBxx \
	-I$(STM32_CORE)/libraries/USBDevice/inc \
	-I$(STM32_CORE)/system/Middlewares/ST/STM32_USB_Device_Library/Core/Inc \
	-I$(STM32_CORE)/system/Middlewares/ST/STM32_USB_Device_Library/Core/Src \
	-I$(STM32_CORE)/libraries/VirtIO/inc \
	-I$(STM32_CORE)/system/Middlewares/OpenAMP \
	-I$(STM32_CORE)/system/Middlewares/OpenAMP/open-amp/lib/include \
	-I$(STM32_CORE)/system/Middlewares/OpenAMP/libmetal/lib/include \
	-I$(STM32_CORE)/system/Middlewares/OpenAMP/virtual_driver \
	-I$(STM32_TOOLS)/CMSIS/6.3.0/CMSIS/Core/Include \
	-I$(STM32_CORE)/system/Drivers/CMSIS/Device/ST/STM32WBxx/Include \
	-I$(STM32_CORE)/system/Drivers/CMSIS/Device/ST/STM32WBxx/Source \
	-I$(STM32_CORE)/system/Drivers/CMSIS/Device/ST/STM32WBxx/Source/Templates/gcc \
	-I$(STM32_TOOLS)/CMSIS_DSP/1.17.0/Include \
	-I$(STM32_TOOLS)/CMSIS_DSP/1.17.0/PrivateInclude \
	-I$(STM32_CORE)/cores/arduino \
	'-I$(STM32_VARIANT)' \
	-I$(STM32_CORE)/libraries/SrcWrapper/src

CORE_SRCS = $(filter $(STM32_CORE)/cores/%,$(STM32_BASE_SRCS))
WRAPPER_SRCS = $(filter-out $(STM32_CORE)/cores/%,$(STM32_BASE_SRCS))

OWN_CPP_SRCS = \
	stm32.ino \
	$(PROGRAMS)/MoodLight/MoodLight.cpp

CORE_OBJS = $(foreach s,$(CORE_SRCS),$(BUILD)/core/$(notdir $(s)).o)
WRAPPER_OBJS = $(foreach s,$(WRAPPER_SRCS),$(BUILD)/wrapper/$(notdir $(s)).o)
OWN_OBJS = $(foreach s,$(OWN_CPP_SRCS),$(BUILD)/own/$(notdir $(s)).o)

all:
	rsync -a --delete --exclude /build $(ROOT)/ $(HOST):$(REMOTE_DIR)/
	ssh $(HOST) "cd $(REMOTE_DIR)/platform/mcu/stm32 && make app"
	mkdir -p $(BUILD)
	scp $(HOST):$(REMOTE_DIR)/build/stm32/app.bin $(BUILD)/app.bin

app: $(BUILD)/app.bin

define CPP_RULE
$(BUILD)/$(1)/$(notdir $(2)).o: $(2)
	@mkdir -p $(BUILD)/$(1)
	$(STM32_GCC_BIN)/arm-none-eabi-g++ $(MCU) $(CXXFLAGS) $(DEFINES) $(INC) -x c++ '$(2)' -o $$@
endef

define C_RULE
$(BUILD)/$(1)/$(notdir $(2)).o: $(2)
	@mkdir -p $(BUILD)/$(1)
	$(STM32_GCC_BIN)/arm-none-eabi-gcc $(MCU) $(CFLAGS) $(DEFINES) $(INC) '$(2)' -o $$@
endef

define S_RULE
$(BUILD)/$(1)/$(notdir $(2)).o: $(2)
	@mkdir -p $(BUILD)/$(1)
	$(STM32_GCC_BIN)/arm-none-eabi-gcc $(MCU) $(ASFLAGS) $(DEFINES) $(INC) '$(2)' -o $$@
endef

$(foreach s,$(filter %.cpp,$(CORE_SRCS)),$(eval $(call CPP_RULE,core,$(s))))
$(foreach s,$(filter %.c,$(CORE_SRCS)),$(eval $(call C_RULE,core,$(s))))
$(foreach s,$(filter %.S,$(CORE_SRCS)),$(eval $(call S_RULE,core,$(s))))
$(foreach s,$(filter %.cpp,$(WRAPPER_SRCS)),$(eval $(call CPP_RULE,wrapper,$(s))))
$(foreach s,$(filter %.c,$(WRAPPER_SRCS)),$(eval $(call C_RULE,wrapper,$(s))))
$(foreach s,$(OWN_CPP_SRCS),$(eval $(call CPP_RULE,own,$(s))))

$(BUILD)/own/stm32.ino.o: $(KERNAL)/kernal.h $(KERNAL)/input.h $(KERNAL)/button.h $(PROGRAMS)/Command.h $(KERNAL)/config.h $(PROGRAMS)/Program.h $(KERNAL)/Executable.h

$(BUILD)/kernal.a: FORCE
	$(MAKE) -C $(KERNAL) ../build/stm32/kernal.a BUILD=../build/stm32 \
		CXX='$(STM32_GCC_BIN)/arm-none-eabi-g++' AR='$(STM32_GCC_BIN)/arm-none-eabi-gcc-ar' \
		CXXFLAGS='$(MCU) $(CXXFLAGS) -DHAS_WIRED_PADS'

$(BUILD)/core.a: $(CORE_OBJS)
	rm -f $@
	$(STM32_GCC_BIN)/arm-none-eabi-gcc-ar rcs $@ $^

$(BUILD)/app.elf: $(OWN_OBJS) $(BUILD)/kernal.a $(WRAPPER_OBJS) $(BUILD)/core.a
	$(STM32_GCC_BIN)/arm-none-eabi-gcc $(MCU) -Os -DNDEBUG --specs=nano.specs \
		-Wl,--defsym=LD_FLASH_OFFSET=0x0 -Wl,--defsym=LD_MAX_SIZE=524288 -Wl,--defsym=LD_MAX_DATA_SIZE=196608 \
		-Wl,--cref -Wl,--check-sections -Wl,--gc-sections -Wl,--entry=Reset_Handler -Wl,--unresolved-symbols=report-all -Wl,--warn-common \
		'-Wl,--default-script=$(STM32_VARIANT)/ldscript.ld' -Wl,--script=$(STM32_CORE)/system/ldscript.ld \
		-Wl,-Map,$(BUILD)/app.map -Wl,--no-warn-rwx-segments -o $@ \
		-Wl,--start-group $(OWN_OBJS) $(BUILD)/kernal.a $(WRAPPER_OBJS) $(BUILD)/core.a -lc -Wl,--end-group -lm -lgcc -lstdc++

$(BUILD)/app.bin: $(BUILD)/app.elf
	$(STM32_GCC_BIN)/arm-none-eabi-objcopy -O binary $< $@

clean:
	rm -rf $(BUILD)

FORCE:

.PHONY: all app clean FORCE
