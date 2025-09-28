# MCU and bootloader
MCU = RP2040
BOOTLOADER = rp2040

# Features
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes
RAW_ENABLE = yes
CONSOLE_ENABLE = yes

# Use extended matrix scanning
CUSTOM_MATRIX = lite
SRC += shego75_adc.c
SRC += display.c

# Analog driver for RP2040
ANALOG_DRIVER_REQUIRED = yes
ANALOG_DRIVER = rp2040_adc

# WS2812 driver
WS2812_DRIVER = vendor

# RGB features
SIGNALRGB_ENABLE = yes
RGB_MATRIX_ENABLE = yes

# Optimizations
LTO_ENABLE = yes