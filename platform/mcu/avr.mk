AVR_CORE = /root/.arduino15/packages/arduino/hardware/avr/1.8.8
AVR_GCC_BIN = /root/.arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin
AVR_ARDUINO_LIBS = /root/Arduino/libraries

AVR_BASE_SRCS = \
	$(AVR_CORE)/cores/arduino/CDC.cpp \
	$(AVR_CORE)/cores/arduino/PluggableUSB.cpp \
	$(AVR_CORE)/cores/arduino/HardwareSerial0.cpp \
	$(AVR_CORE)/cores/arduino/HardwareSerial.cpp \
	$(AVR_CORE)/cores/arduino/HardwareSerial2.cpp \
	$(AVR_CORE)/cores/arduino/HardwareSerial1.cpp \
	$(AVR_CORE)/cores/arduino/IPAddress.cpp \
	$(AVR_CORE)/cores/arduino/HardwareSerial3.cpp \
	$(AVR_CORE)/cores/arduino/Print.cpp \
	$(AVR_CORE)/cores/arduino/Tone.cpp \
	$(AVR_CORE)/cores/arduino/Stream.cpp \
	$(AVR_CORE)/cores/arduino/USBCore.cpp \
	$(AVR_CORE)/cores/arduino/WInterrupts.c \
	$(AVR_CORE)/cores/arduino/WMath.cpp \
	$(AVR_CORE)/cores/arduino/abi.cpp \
	$(AVR_CORE)/cores/arduino/hooks.c \
	$(AVR_CORE)/cores/arduino/WString.cpp \
	$(AVR_CORE)/cores/arduino/wiring.c \
	$(AVR_CORE)/cores/arduino/new.cpp \
	$(AVR_CORE)/cores/arduino/wiring_analog.c \
	$(AVR_CORE)/cores/arduino/wiring_digital.c \
	$(AVR_CORE)/cores/arduino/wiring_pulse.S \
	$(AVR_CORE)/cores/arduino/wiring_pulse.c \
	$(AVR_CORE)/cores/arduino/wiring_shift.c \
	$(AVR_CORE)/cores/arduino/main.cpp

AVR_NEOPIXEL_SRCS = \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/Adafruit_NeoPixel.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/Adafruit_Neopixel_RP2.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/esp.c \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/esp8266.c \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/kendyte_k210.c \
	$(AVR_ARDUINO_LIBS)/Adafruit_NeoPixel/psoc6.c

AVR_ST77XX_SRCS = \
	$(AVR_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST77xx.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7735.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7789.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7796S.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_GFX.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_GrayOLED.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_SPITFT.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_GFX_Library/src/glcdfont.c \
	$(AVR_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_BusIO_Register.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_GenericDevice.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_I2CDevice.cpp \
	$(AVR_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_SPIDevice.cpp \
	$(AVR_CORE)/libraries/SPI/src/SPI.cpp \
	$(AVR_CORE)/libraries/Wire/src/Wire.cpp \
	$(AVR_CORE)/libraries/Wire/src/utility/twi.c
