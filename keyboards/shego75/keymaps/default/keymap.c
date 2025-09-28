// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Custom 4x4 ortho layout macro for cav16 (15 keys, encoder knob in top right)
#define LAYOUT_cav1( \
	k00, k01, k02, \
	k10, k11, k12, k13, \
	k20, k21, k22, k23, \
	k30, k31, k32, k33  \
) \
	{ \
		{ k00, k01, k02, KC_NO }, \
		{ k10, k11, k12, k13 }, \
		{ k20, k21, k22, k23 }, \
		{ k30, k31, k32, k33 }  \
	}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Layer 0: Default layer
     * Top right has encoder (no switch wired to [0,3])
     * ┌───┬───┬───┬───┐
     * │ 7 │ 8 │ 9 │ENC│ <- Encoder physically here
     * ├───┼───┼───┼───┤
     * │ 4 │ 5 │ 6 │ * │
     * ├───┼───┼───┼───┤
     * │ 1 │ 2 │ 3 │ - │
     * ├───┼───┼───┼───┤
     * │ 0 │ . │ENT│ + │
     * └───┴───┴───┴───┘
     */
    [0] = LAYOUT_cav1(
        KC_1,    KC_2,    KC_3,       // [0,3] no switch - encoder here
        KC_Q,    KC_W,    KC_E,    KC_R,
        KC_A,    KC_S,    KC_D,    KC_F,
        KC_Z,    KC_X,    KC_C,    KC_V
    ),
    
    /*
     * Layer 1: Function keys
     */
    [1] = LAYOUT_cav1(
        KC_F7,   KC_F8,   KC_F9,       // [0,3] no switch - encoder here
        KC_F4,   KC_F5,   KC_F6,   KC_F11,
        KC_F1,   KC_F2,   KC_F3,   KC_F12,
        KC_ESC,  KC_TAB,  KC_SPC,  KC_BSPC
    ),
    
    /*
     * Layer 2: RGB Controls
     */
    [2] = LAYOUT_cav1(
        RGB_TOG, RGB_MOD, RGB_HUI,     // [0,3] no switch - encoder here  
        RGB_VAI, RGB_VAD, RGB_SAI, RGB_SAD,
        RGB_SPI, RGB_SPD, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
    
    /*
     * Layer 3: Empty for customization
     */
    [3] = LAYOUT_cav1(
        KC_TRNS, KC_TRNS, KC_TRNS,     // [0,3] no switch - encoder here
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    )
};

// Encoder handling - Volume up/down/mute (inverted rotation)
bool encoder_update_user(uint8_t index, bool clockwise) {
    if (index == 0) {
        if (clockwise) {
            tap_code(KC_VOLD);  // Volume down (inverted)
        } else {
            tap_code(KC_VOLU);  // Volume up (inverted)
        }
    }
    return false;
}

// Custom key handling for encoder switch (mute)
void matrix_scan_user(void) {
    static bool encoder_switch_pressed = false;
    static uint16_t encoder_switch_timer = 0;
    
    // Read encoder switch pin
    bool switch_state = !readPin(GP21);  // Active low (assuming pullup)
    
    if (switch_state && !encoder_switch_pressed) {
        // Switch just pressed
        encoder_switch_pressed = true;
        encoder_switch_timer = timer_read();
    } else if (!switch_state && encoder_switch_pressed) {
        // Switch just released
        encoder_switch_pressed = false;
        if (timer_elapsed(encoder_switch_timer) > 50) {  // Debounce
            tap_code(KC_MUTE);  // Send mute
        }
    }
}

void keyboard_post_init_user(void) {
    // Set encoder switch pin as input with pullup
    setPinInputHigh(GP21);
}