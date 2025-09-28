#include "raw_hid.h"
#include "rgb_matrix.h"

void raw_hid_receive_kb(uint8_t *data, uint8_t length) {
    // This is the keyboard-level hook (safe with VIA)
    for (int i = 0; i < DRIVER_LED_TOTAL && (i*3+2) < length; i++) {
        uint8_t g = data[i*3 + 0];
        uint8_t r = data[i*3 + 1];
        uint8_t b = data[i*3 + 2];
        rgb_matrix_set_color(i, r, g, b);
    }
}
