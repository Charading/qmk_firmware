UART & Telemetry integration

What I changed:
- Removed onboard ST7735 display initialization in `shego75.c`. The keyboard now uses UART to ask a remote MCU (ESP32) to handle display test/animation.
- Added `uart.h` / `uart.c` with simple UART init/send helpers (uses UART0 TX on GP0 at 115200).
- Added telemetry helpers in `shego75_adc.c` that can send ADC/voltage readings via raw HID packets for a PC GUI.
- Added two custom keycodes in `keymaps/via/keymap.c`:
  - `TEL_VOLT` toggles periodic raw-HID telemetry of ADC readings.
  - `ESP_MENU` sends a `MENU_OPEN\n` string over UART to the ESP32 to open a menu.

HID telemetry packet format (simple):
- Packet starts with ASCII 'V' (0x56)
- Next byte: count (number of 16-bit ADC samples included, max 32 per packet)
- Followed by `count` little-endian 16-bit ADC values (LSB then MSB)

On the PC GUI side:
- Listen for raw HID reports from the keyboard.
- When a report starting with 'V' is received, parse the following count and 16-bit samples and render a bar graph.

UART commands sent to ESP32:
- "DISPLAY_TEST\n" : ask remote MCU to show a test pattern
- "DISPLAY_START_ANIM\n" : start GIF/animation playback
- "MENU_OPEN\n" : tell remote MCU to open a menu

Notes & next steps:
- Adjust `UART_TX_PIN` in `uart.c` if GP0 is not desired.
- Ensure the remote MCU firmware recognises the command strings above.
- The code uses QMK's `raw_hid_send` function; ensure Raw HID is enabled in your build if you want telemetry over HID.
