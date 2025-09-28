# MCU and bootloader
MCU = RP2040
BOOTLOADER = rp2040

# Features
ENCODER_ENABLE = yes

# Optimizations
LTO_ENABLE = yes

VIA_ENABLE = yes

RAW_ENABLE = yes

# Use extended matrix scanning (not complete custom)
CUSTOM_MATRIX = lite
SRC += matrix.c

# Enable analog for RP2040
ANALOG_DRIVER_REQUIRED = yes
ANALOG_DRIVER = rp2040_adc

# Dual WS2812 support
WS2812_DRIVER = vendor
RGB_MATRIX_ENABLE = yes
# RGBLIGHT_ENABLE = yes

# Use the QMK analog driver
ANALOG_DRIVER = rp2040_adc

# Ignore warnings and errors
# ALLOW_WARNINGS = yes