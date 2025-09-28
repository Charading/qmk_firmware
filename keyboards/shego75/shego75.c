#include "raw_hid.h"
#include "rgb_matrix.h"
#include "uart.h"

void raw_hid_receive_kb(uint8_t *data, uint8_t length) {
    // This is the keyboard-level hook (safe with VIA)
    for (int i = 0; i < RGB_MATRIX_LED_COUNT && (i*3+2) < length; i++) {
        uint8_t g = data[i*3 + 0];
        uint8_t r = data[i*3 + 1];
        uint8_t b = data[i*3 + 2];
        rgb_matrix_set_color(i, r, g, b);
    }
}

void keyboard_post_init_kb(void) {
    // Inform console that post-init is running. Display control is handled
    // by an external MCU connected via UART (ESP32). Disable onboard
    // RGB briefly while we notify the remote MCU.
    uprintf("Hello from shego75 keyboard (UART display control)\n");
    rgb_matrix_disable_noeeprom();

    // Initialize UART subsystem (implemented in uart.c)
    uart_init_and_welcome();

    // Ask remote MCU to show a test pattern and start animation. Adjust
    // command strings on the remote side to match these tokens.
    uart_send_string("DISPLAY_TEST\n");
    wait_ms(1000);
    uart_send_string("DISPLAY_START_ANIM\n");

    // Re-enable RGB
    rgb_matrix_enable_noeeprom();
}

void housekeeping_task_kb(void) {
    // No onboard display. External MCU controls the screen over UART.
    // Intentionally left empty to avoid unsolicited UART traffic.
}
