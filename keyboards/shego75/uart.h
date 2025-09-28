// Simple UART helper for 0shego75
#pragma once

#include <stdint.h>

void uart_init_and_welcome(void);
void uart_send_string(const char* str);
