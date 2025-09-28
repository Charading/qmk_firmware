// uart.c - small UART helper for 0shego75
#include "uart.h"

#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"

#ifndef UART_ID
#define UART_ID uart0
#endif

#ifndef UART_TX_PIN
#define UART_TX_PIN 0
#endif

#ifndef UART_BAUD
#define UART_BAUD 115200
#endif

void uart_init_and_welcome(void) {
    uart_init(UART_ID, UART_BAUD);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    uart_set_hw_flow(UART_ID, false, false);
    uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE);
    sleep_ms(10);
    uart_puts(UART_ID, "QMK_UART_READY\n");
}

void uart_send_string(const char* str) {
    if (!str) return;
    uart_puts(UART_ID, str);
}
