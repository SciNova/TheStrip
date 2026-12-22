ESP32_CORE = /root/.arduino15/packages/esp32/hardware/esp32/3.3.12
ESP32_LIBS = /root/.arduino15/packages/esp32/tools/esp32-libs/3.3.12
ESP32_ARDUINO_LIBS = /root/Arduino/libraries

ESP32_BASE_SRCS = \
	$(ESP32_CORE)/cores/esp32/ColorFormat.c \
	$(ESP32_CORE)/cores/esp32/Esp.cpp \
	$(ESP32_CORE)/cores/esp32/FirmwareMSC.cpp \
	$(ESP32_CORE)/cores/esp32/FunctionalInterrupt.cpp \
	$(ESP32_CORE)/cores/esp32/HEXBuilder.cpp \
	$(ESP32_CORE)/cores/esp32/HWCDC.cpp \
	$(ESP32_CORE)/cores/esp32/HardwareSerial.cpp \
	$(ESP32_CORE)/cores/esp32/HashBuilder.cpp \
	$(ESP32_CORE)/cores/esp32/IPAddress.cpp \
	$(ESP32_CORE)/cores/esp32/MD5Builder.cpp \
	$(ESP32_CORE)/cores/esp32/MacAddress.cpp \
	$(ESP32_CORE)/cores/esp32/Print.cpp \
	$(ESP32_CORE)/cores/esp32/Stream.cpp \
	$(ESP32_CORE)/cores/esp32/StreamString.cpp \
	$(ESP32_CORE)/cores/esp32/StringUtils.cpp \
	$(ESP32_CORE)/cores/esp32/Tone.cpp \
	$(ESP32_CORE)/cores/esp32/USB.cpp \
	$(ESP32_CORE)/cores/esp32/USBCDC.cpp \
	$(ESP32_CORE)/cores/esp32/USBHost.cpp \
	$(ESP32_CORE)/cores/esp32/USBMSC.cpp \
	$(ESP32_CORE)/cores/esp32/WMath.cpp \
	$(ESP32_CORE)/cores/esp32/WString.cpp \
	$(ESP32_CORE)/cores/esp32/base64.cpp \
	$(ESP32_CORE)/cores/esp32/cbuf.cpp \
	$(ESP32_CORE)/cores/esp32/firmware_msc_fat.c \
	$(ESP32_CORE)/cores/esp32/freertos_stats.cpp \
	$(ESP32_CORE)/cores/esp32/idf_openthread_mpool_wrapper.c \
	$(ESP32_CORE)/cores/esp32/libb64/cdecode.c \
	$(ESP32_CORE)/cores/esp32/libb64/cencode.c \
	$(ESP32_CORE)/cores/esp32/main.cpp \
	$(ESP32_CORE)/cores/esp32/stdlib_noniso.c \
	$(ESP32_CORE)/cores/esp32/wiring_pulse.c \
	$(ESP32_CORE)/cores/esp32/wiring_shift.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-ldo.c \
	$(ESP32_CORE)/cores/esp32/chip-debug-report.cpp \
	$(ESP32_CORE)/cores/esp32/esp32-hal-adc.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-bt.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-cpu.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-dac.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-gpio.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-hosted.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-i2c-ng.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-i2c-slave.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-i2c.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-ledc.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-log-wrapper.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-matrix.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-misc.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-periman.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-psram.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-rgb-led.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-rmt.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-sigmadelta.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-spi.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-time.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-timer.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-tinyusb.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-touch-ng.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-touch.c \
	$(ESP32_CORE)/cores/esp32/esp32-hal-uart.c

ESP32_BLE_SRCS = \
	$(ESP32_CORE)/libraries/BLE/src/BLE2901.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLE2902.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLE2904.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEAddress.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEAdvertisedDevice.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEAdvertising.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEBeacon.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLECharacteristic.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLECharacteristicMap.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEClient.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEDescriptor.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEDescriptorMap.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEDevice.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEEddystoneTLM.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEEddystoneURL.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEExceptions.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEHIDDevice.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLERemoteCharacteristic.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLERemoteDescriptor.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLERemoteService.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEScan.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLESecurity.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEServer.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEService.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEServiceMap.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEUUID.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEUtils.cpp \
	$(ESP32_CORE)/libraries/BLE/src/BLEValue.cpp \
	$(ESP32_CORE)/libraries/BLE/src/FreeRTOS.cpp \
	$(ESP32_CORE)/libraries/BLE/src/GeneralUtils.cpp \
	$(ESP32_CORE)/libraries/Preferences/src/Preferences.cpp

ESP32_NEOPIXEL_SRCS = \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/Adafruit_NeoPixel.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/Adafruit_Neopixel_RP2.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/esp.c \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/esp8266.c \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/kendyte_k210.c \
	$(ESP32_ARDUINO_LIBS)/Adafruit_NeoPixel/psoc6.c

ESP32_ST77XX_SRCS = \
	$(ESP32_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST77xx.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7735.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7789.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_ST7735_and_ST7789_Library/Adafruit_ST7796S.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_GFX.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_GrayOLED.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_GFX_Library/src/Adafruit_SPITFT.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_GFX_Library/src/glcdfont.c \
	$(ESP32_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_BusIO_Register.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_GenericDevice.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_I2CDevice.cpp \
	$(ESP32_ARDUINO_LIBS)/Adafruit_BusIO/Adafruit_SPIDevice.cpp \
	$(ESP32_CORE)/libraries/SPI/src/SPI.cpp \
	$(ESP32_CORE)/libraries/Wire/src/Wire.cpp
