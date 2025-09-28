#pragma once

// Rotary encoder - CLK19, DT20, SW21

// RGB Matrix - 15 LEDs (no LED at encoder position [0,3], 10 Ambient LEDs)
#define WS2812_DI_PIN GP22
#define RGB_MATRIX_LED_COUNT 25

// Underglow - 10 ambient LEDs on GP9  
// #define RGBLIGHT_LED_COUNT 10
// #define WS2812_DI_PIN_RGBLIGHT GP9

#define DRIVER_LED_TOTAL 25

// Split configuration
#define WS2812_LED_COUNT_1 15  // Per-key LEDs on GP8
#define WS2812_LED_COUNT_2 10  // Ambient LEDs on GP9

#define MATRIX_ROWS 4
#define MATRIX_COLS 4

// RGB Matrix configuration (for per-key LEDs)

#define RGB_MATRIX_KEYPRESSES
#define RGB_MATRIX_KEYRELEASES
#define RGB_MATRIX_FRAMEBUFFER_EFFECTS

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


// Debounce and performance
#define DEBOUNCE 5
#define USB_POLLING_INTERVAL_MS 1

