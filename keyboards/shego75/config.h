#pragma once

// Custom configuration for shego75
// Matrix and pin configurations are now in keyboard.json

// RGB Matrix configuration (for per-key LEDs)

// RGB Matrix support is not enabled by default to avoid missing global headers.
// If you need RGB matrix, set this in a global config or enable the module and
// ensure the build environment provides the rgb_matrix headers.

// Underglow configuration
#define RGBLIGHT_EFFECT_BREATHING
#define RGBLIGHT_EFFECT_RAINBOW_MOOD
#define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#define RGBLIGHT_EFFECT_SNAKE
#define RGBLIGHT_EFFECT_KNIGHT
#define RGBLIGHT_EFFECT_CHRISTMAS
#define RGBLIGHT_EFFECT_STATIC_GRADIENT
#define RGBLIGHT_EFFECT_RGB_TEST
#define RGBLIGHT_EFFECT_ALTERNATING
#define RGBLIGHT_EFFECT_TWINKLE

// ST7735 SPI pin configuration (ensure these match your wiring)
#ifndef SPI_SCK
#define SPI_SCK GP2
#endif
#ifndef SPI_MOSI
#define SPI_MOSI GP3
#endif
#ifndef SPI_RES
#define SPI_RES GP8
#endif
#ifndef SPI_DC
#define SPI_DC GP10
#endif
#ifndef SPI_CS
#define SPI_CS GP9
#endif

// Display dimensions (ST7735R 128x128 panel)
#ifndef SPI_WIDTH
#define SPI_WIDTH 128
#endif
#ifndef SPI_HEIGHT
#define SPI_HEIGHT 128
#endif

// Debounce and performance
#define DEBOUNCE 5
#define USB_POLLING_INTERVAL_MS 1

// Build-time option: include GIF animation assets and playback.
// Set to 0 to omit large GIF data from the firmware (helps reduce flash usage).
#ifndef BUILD_WITH_GIFS
#define BUILD_WITH_GIFS 0
#endif
