//shego75_adc.c
#include QMK_KEYBOARD_H
#include "quantum.h"
#include "matrix.h"
#include "analog.h"
#include "wait.h"
#include "debug.h"
#include "timer.h"
#include "print.h"
#include <stdio.h>
#include <stdarg.h>

#include "uart.h"
#include "raw_hid.h"

// UART configuration for debug output
#define DEBUG_TX_PIN GP1  // Debug UART output pin
#define BAUD_RATE 115200

// MUX control pins for shego75 - S0..S3 select channel on all HC4067s
#define MUX_S0 GP18
#define MUX_S1 GP19
#define MUX_S2 GP17
#define MUX_S3 GP16
// Only MUX4/5/6 have enable pins controlled by firmware (active low)
// MUX1/2/3 enable lines are left floating / tied on the board and should
// not be driven by firmware.
#define MUX4_EN GP22
#define MUX5_EN GP23
#define MUX6_EN GP24
// ADC pins
// MUX1/2/3 have dedicated ADC inputs; MUX4/5/6 share a common ADC (GP29)
#define MUX1_ADC_PIN GP26  // ADC0
#define MUX2_ADC_PIN GP27  // ADC1
#define MUX3_ADC_PIN GP28  // ADC2
#define MUX456_ADC_PIN GP29 // ADC3 shared by MUX4, MUX5, MUX6


// ===============================
// === ABSOLUTE THRESHOLD DETECTION ===
// ===============================

// Absolute threshold detection (much simpler than baseline system)
// When magnet is nearby, ADC reading drops significantly below normal ~200-500 range
// Threshold: anything below 1 = key pressed
#define MAGNET_THRESHOLD 600

// Remove complex threshold arrays - using simple absolute detection now

// (Removed unused debounce arrays; using press_count/release_count instead)

// Continuous voltage monitoring
static uint32_t last_voltage_dump_time = 0;
#define VOLTAGE_DUMP_INTERVAL 1000  // 1000ms = 1 second for testing

// (UART code removed)



// ===============================
// ====== SENSOR KEYMAPPING ======
// ===============================

// Remove baseline system - using absolute detection now
// OLD: static uint16_t key_baseline[96] = {0}; // REMOVED

// Map MUX channels to matrix positions
typedef struct {
    uint8_t row;
    uint8_t col;
    uint16_t keycode;
} key_mapping_t;

// MUX1 channel mappings
static const key_mapping_t mux1_keys[16] = {
    {0, 1, KC_2},        // i0 -> HE17 -> "2"
    {3, 1, KC_F1},       // i1 -> HE2  -> "F1" (moved to row 3)
    {0, 2, KC_1},        // i2 -> HE16 -> "1"
    {0, 0, KC_ESC},      // i3 -> HE1  -> "Esc"
    {1, 0, KC_GRV},      // i4 -> HE15 -> "`"
    {1, 1, KC_TAB},      // i5 -> HE30 -> "Tab"
    {2, 0, KC_CAPS},     // i6 -> HE45 -> "Caps Lock"
    {3, 0, KC_LSFT},     // i7 -> HE59 -> "Shift (L)"
    {4, 0, KC_Z},        // i8 -> HE60 -> "Z"
    {1, 2, KC_W},        // i9 -> HE32 -> "W"
    {5, 0, KC_LGUI},     // i10 -> HE73 -> "Win"
    {2, 1, KC_A},        // i11 -> HE46 -> "A"
    {1, 3, KC_Q},        // i12 -> HE31 -> "Q"
    {3, 2, KC_F2},       // i13 -> HE3  -> "F2" (moved to row 3)
    {3, 3, KC_F3},       // i14 -> HE4  -> "F3" (moved to row 3)
    {0, 3, KC_3},        // i15 -> HE18 -> "3"
};

// MUX2 channel mappings
static const key_mapping_t mux2_keys[16] = {
    {1, 4, KC_E},        // i0 -> HE33 -> "E"
    {0, 4, KC_4},        // i1 -> HE19 -> "4"
    {3, 4, KC_F4},       // i2 -> HE5  -> "F4" (moved to row 3)
    {2, 2, KC_S},        // i3 -> HE47 -> "S"
    {5, 1, KC_LALT},     // i4 -> HE74 -> "Alt (L)"
    {4, 1, KC_X},        // i5 -> HE61 -> "X"
    {2, 3, KC_D},        // i6 -> HE48 -> "D"
    {4, 2, KC_C},        // i7 -> HE62 -> "C"
    {4, 3, KC_V},        // i8 -> HE63 -> "V"
    {2, 4, KC_F},        // i9 -> HE49 -> "F"
    {2, 5, KC_G},        // i10 -> HE50 -> "G"
    {3, 5, KC_F5},       // i11 -> HE6  -> "F5" (moved to row 3)
    {0, 5, KC_5},        // i12 -> HE20 -> "5"
    {1, 5, KC_R},        // i13 -> HE34 -> "R"
    {255, 255, KC_NO},   // i14 -> GND
    {255, 255, KC_NO},   // i15 -> GND
};

// MUX3 channel mappings
static const key_mapping_t mux3_keys[16] = {
    {0, 6, KC_6},        // i0 -> HE21 -> "6"
    {3, 6, KC_F6},       // i1 -> HE7  -> "F6" (moved to row 3)
    {3, 7, KC_F7},       // i2 -> HE8  -> "F7" (moved to row 3)
    {0, 7, KC_7},        // i3 -> HE22 -> "7"
    {2, 6, KC_H},        // i4 -> HE51 -> "H"
    {4, 6, KC_N},        // i5 -> HE65 -> "N"
    {4, 5, KC_B},        // i6 -> HE64 -> "B"
    {5, 6, KC_SPC},      // i7 -> HE75 -> "Space"
    {255, 255, KC_NO},   // i8 -> GND
    {255, 255, KC_NO},   // i9 -> GND
    {255, 255, KC_NO},   // i10 -> GND
    {255, 255, KC_NO},   // i11 -> GND
    {255, 255, KC_NO},   // i12 -> GND
    {2, 7, KC_J},        // i13 -> HE52 -> "J"
    {1, 7, KC_U},        // i14 -> HE37 -> "U"
    {1, 6, KC_Y},        // i15 -> HE36 -> "Y"
};

// MUX4 channel mappings
static const key_mapping_t mux4_keys[16] = {
    {255, 255, KC_NO},   // i0 -> GND
    {255, 255, KC_NO},   // i1 -> GND
    {255, 255, KC_NO},   // i2 -> GND
    {255, 255, KC_NO},   // i3 -> GND
    {4, 8, KC_COMM},     // i4 -> HE67 -> ","
    {4, 7, KC_M},        // i5 -> HE66 -> "M"
    {255, 255, KC_NO},   // i6 -> GND
    {255, 255, KC_NO},   // i7 -> GND
    {4, 9, KC_DOT},      // i8 -> HE68 -> "."
    {2, 9, KC_L},        // i9 -> HE54 -> "L"
    {255, 255, KC_NO},   // i10 -> GND
    {255, 255, KC_NO},   // i11 -> GND
    {1, 9, KC_O},        // i12 -> HE39 -> "O"
    {0, 8, KC_8},        // i13 -> HE23 -> "8"
    {3, 8, KC_F8},       // i14 -> HE9  -> "F8" (moved to row 3)
    {0, 9, KC_9},        // i15 -> HE24 -> "9"
};

// MUX5 channel mappings
static const key_mapping_t mux5_keys[16] = {
    {1, 10, KC_P},       // i0 -> HE40 -> "P"
    {0, 10, KC_0},       // i1 -> HE25 -> "0"
    {3, 9, KC_F9},       // i2 -> HE10 -> "F9" (moved to row 3)
    {255, 255, KC_NO},   // i3 -> GND
    {255, 255, KC_NO},   // i4 -> GND
    {255, 255, KC_NO},   // i5 -> GND
    {255, 255, KC_NO},   // i6 -> GND
    {2, 10, KC_SCLN},    // i7 -> HE55 -> ";"
    {4, 10, KC_SLSH},    // i8 -> HE69 -> "/"
    {5, 9, KC_NO},       // i9 -> HE77 -> "Fn"
    {5, 8, KC_RALT},     // i10 -> HE76 -> "Alt (R)"
    {5, 7, KC_RCTL},     // i11 -> HE78 -> "Ctrl (R)"
    {2, 11, KC_QUOT},    // i12 -> HE56 -> "'"
    {1, 11, KC_LBRC},    // i13 -> HE41 -> "["
    {3, 10, KC_F10},     // i14 -> HE11 -> "F10" (moved to row 3)
    {0, 11, KC_MINS},    // i15 -> HE26 -> "-"
};

// MUX6 channel mappings
static const key_mapping_t mux6_keys[16] = {
    {4, 11, KC_F12},     // i0 -> HE13 -> "F12" (moved to row 4)
    {1, 12, KC_RBRC},    // i1 -> HE42 -> "]"
    {0, 12, KC_EQL},     // i2 -> HE27 -> "="
    {4, 12, KC_F11},     // i3 -> HE12 -> "F11" (moved to row 4)
    {4, 13, KC_RSFT},    // i4 -> HE70 -> "Shift (R)" (moved to row 4)
    {5, 10, KC_LEFT},    // i5 -> HE79 -> "Left Arrow"
    {5, 11, KC_UP},      // i6 -> HE71 -> "Up Arrow"
    {2, 12, KC_ENT},     // i7 -> HE57 -> "Enter"
    {5, 12, KC_DOWN},    // i8 -> HE80 -> "Down Arrow"
    {5, 13, KC_RGHT},    // i9 -> HE81 -> "Right Arrow"
    {4, 14, KC_PGDN},    // i10 -> HE58 -> "PgDn" (moved to row 4)
    {5, 14, KC_PGUP},    // i11 -> HE44 -> "PgUp" (moved to row 5)
    {5, 15, KC_HOME},    // i12 -> HE29 -> "Home" (moved to row 5)
    {0, 13, KC_TRNS},     // i13 -> HE14 -> "Delete" (transparent for now, causing issues)
    {1, 13, KC_BSLS},    // i14 -> HE43 -> "Backslash"
    {0, 14, KC_BSPC},    // i15 -> HE28 -> "Backspace"
};

// Key state tracking (only 48 sensors for 3 muxes)
static bool key_pressed[96];

// Remove get_key_name function - no longer needed for compact debug output
// static const char* get_key_name(uint16_t keycode) { ... } // REMOVED

static uint32_t key_timer[96];
// Tracks whether we've sent (registered) the HID code for a sensor
// consecutive confirmation counters to avoid transient flips
static uint8_t press_count[96];
static uint8_t release_count[96];
static matrix_row_t matrix_state[MATRIX_ROWS];

// SOCD state tracking for A and D keys
static bool a_pressed = false;
static bool d_pressed = false;
static bool a_was_last = false; // Track which was pressed last

// Debug counter to limit output
static uint32_t debug_counter = 0;

#define DEBOUNCE_MS 15
#define HYSTERESIS 20  // Hysteresis to prevent bouncing

// Debug output control
static bool debug_enabled = false;

// Telemetry control: when true, send periodic raw HID packets containing
// compact voltage/ADC values so a PC GUI can render a mini bar graph.
static bool telemetry_hid_enabled = false;

// Public toggle for other modules (declared static here, exposed via functions)
bool telemetry_hid_is_enabled(void) { return telemetry_hid_enabled; }
void telemetry_hid_set_enabled(bool v) { telemetry_hid_enabled = v; }

// Helper: send voltage/ADC telemetry via raw HID. Format: header 'V','D', count, then 16-bit ADCs.
static void send_voltage_hid_dump(uint16_t *values, uint8_t count) {
    if (!values || count == 0) return;
    // Limit packet size to avoid overflowing typical HID endpoints. We'll send up to 32 values.
    uint8_t max = count > 32 ? 32 : count;
    uint8_t pkt[1 + 1 + (2 * 32)]; // 'V' 'n' then sixteens
    uint8_t off = 0;
    pkt[off++] = 'V';
    pkt[off++] = max;
    for (uint8_t i = 0; i < max; i++) {
        pkt[off++] = (uint8_t)(values[i] & 0xFF);
        pkt[off++] = (uint8_t)((values[i] >> 8) & 0xFF);
    }
    // raw_hid_send expects a buffer and length. Use 0 as report ID if necessary.
    raw_hid_send(pkt, off);
}

// Helper: gather ADC readings and send via HID (arranged linear across the 96 sensors)
static void telemetry_dump_all_sensors_hid(void) {
    uint16_t all_sensors[96];
    for (uint8_t ch = 0; ch < 16; ch++) {
        select_mux_channel(ch);
        uint32_t sum = 0;
        for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX1_ADC_PIN); wait_us(20); }
        all_sensors[ch] = (uint16_t)(sum / 4);
        sum = 0; for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX2_ADC_PIN); wait_us(20); }
        all_sensors[16 + ch] = (uint16_t)(sum / 4);
        sum = 0; for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX3_ADC_PIN); wait_us(20); }
        all_sensors[32 + ch] = (uint16_t)(sum / 4);
        // MUX4/5/6 share ADC
        writePinLow(MUX4_EN); writePinHigh(MUX5_EN); writePinHigh(MUX6_EN);
        wait_us(100);
        sum = 0; for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20);} 
        all_sensors[48 + ch] = (uint16_t)(sum / 4);
        writePinHigh(MUX4_EN);
        writePinHigh(MUX4_EN); writePinLow(MUX5_EN); writePinHigh(MUX6_EN);
        wait_us(100);
        sum = 0; for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20);} 
        all_sensors[64 + ch] = (uint16_t)(sum / 4);
        writePinHigh(MUX5_EN);
        writePinHigh(MUX4_EN); writePinHigh(MUX5_EN); writePinLow(MUX6_EN);
        wait_us(100);
        sum = 0; for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20);} 
        all_sensors[80 + ch] = (uint16_t)(sum / 4);
        writePinHigh(MUX6_EN);
    }
    // Send first 32 sensors in one packet, next 32, next 32 to avoid single huge packet
    send_voltage_hid_dump(&all_sensors[0], 32);
    wait_ms(2);
    send_voltage_hid_dump(&all_sensors[32], 32);
    wait_ms(2);
    send_voltage_hid_dump(&all_sensors[64], 32);
}

// Send a menu/open command to the ESP32 via UART
static void uart_send_menu_open(void) {
    uart_send_string("MENU_OPEN\n");
}

// ADC scanning control - set to false to disable scanning temporarily  
// Change to true when you want to enable key scanning again
static bool adc_scanning_enabled = true;

// GPIO0 debug button state (GP0 used for DEBUG_TX_PIN; button disabled)
// static bool debug_button_last_state = false; // tracks GP0
// static uint32_t debug_button_last_press = 0; // tracks GP0 last press time
static bool gp12_last_state = false; // tracks GP12 (debug dump) state
static uint32_t gp12_last_press = 0;

// Helper for debug printing - now uses console output
#define debug_print(...) do { if (debug_enabled) console_printf(__VA_ARGS__); } while(0)

// ===============================
// === DEBUG OUTPUT FUNCTIONS ===
// ===============================

// Enable/disable debug output methods (set to 1 to enable, 0 to disable)
#define ENABLE_DEBUG_HID 1      // HID console output (ENABLED - using QMK console)
#define ENABLE_DEBUG_UART 0     // UART output (DISABLED - was causing issues)
#define ENABLE_DEBUG_SERIAL 0   // Serial output (DISABLED)

// Simple console printf function using QMK's debug system
static void console_printf(const char *fmt, ...) {
    #if ENABLE_DEBUG_HID
    va_list args;
    char buf[512];
    
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    
    // Use QMK's console print functions
    uprintf("%s", buf);  // This should output to the console/COM port
    #endif
}

// Real ADC reading
static uint16_t read_adc_pin(pin_t pin) {
    return analogReadPin(pin);
}

static void select_mux_channel(uint8_t channel) {
    writePin(MUX_S0, (channel & 0x01) ? 1 : 0);
    writePin(MUX_S1, (channel & 0x02) ? 1 : 0);
    writePin(MUX_S2, (channel & 0x04) ? 1 : 0);
    writePin(MUX_S3, (channel & 0x08) ? 1 : 0);
    // **LED GLITCH FIX: Reduce MUX settling time from 50us to 20us**
    wait_us(20);
}

void matrix_init_custom(void) {
    // Initialize console debug output (QMK console over USB)
    debug_enable = true; // Enable QMK debug system
    
    // Send immediate test message to verify console is working
    uprintf("=== SHEGO75 CONSOLE OUTPUT TEST ===\n");
    uprintf("Matrix init starting...\n");
    
    // Setup MUX control pins
    setPinOutput(MUX_S0);
    setPinOutput(MUX_S1);
    setPinOutput(MUX_S2);
    setPinOutput(MUX_S3);
    // Setup EN pins for MUX4/5/6 (active low)
    setPinOutput(MUX4_EN); writePinHigh(MUX4_EN);
    setPinOutput(MUX5_EN); writePinHigh(MUX5_EN);
    setPinOutput(MUX6_EN); writePinHigh(MUX6_EN);

    // GP0 is used as debug TX. Recalibration button on GP0 is disabled while
    // using it as the UART TX pin. If you need GP0 as a button, change
    // DEBUG_TX_PIN to another free GPIO.
    // setPinInputHigh(GP0); // disabled
   
    // Initialize ADC pins
    setPinInputHigh(MUX1_ADC_PIN);
    setPinInputHigh(MUX2_ADC_PIN);
    setPinInputHigh(MUX3_ADC_PIN);
    setPinInputHigh(MUX456_ADC_PIN);
    
    // Initialize state
    // zero the 96-sensor state (we keep arrays sized for 96)
    for (uint8_t i = 0; i < 96; i++) {
        key_pressed[i] = false;
        key_timer[i] = 0;
        press_count[i] = 0;
        release_count[i] = 0;
    }
    
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_state[row] = 0;
    }
    
    // Using absolute threshold detection - no baseline calibration needed!
    console_printf("Console Debug Output Initialized\n");
    console_printf("Using absolute threshold detection (threshold=%d)\n", MAGNET_THRESHOLD);
    console_printf("No baseline calibration needed - much simpler!\n");
    console_printf("shego75_adc matrix_init_custom complete\n");
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    // ADC scanning temporarily disabled - to enable, set adc_scanning_enabled = true
    if (!adc_scanning_enabled) {
        // Clear matrix to ensure no keys are registered while disabled
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            current_matrix[row] = 0;
        }
        return false; // No changes while scanning is disabled
    }
    
    // Normal scanning code below (currently disabled)
    bool changed = false;
    uint32_t now = timer_read32();
    
    // Continuous voltage monitoring every 1 second - organized by keyboard rows
    if (timer_elapsed32(last_voltage_dump_time) >= VOLTAGE_DUMP_INTERVAL) {
        last_voltage_dump_time = now;

        char buf[2048];  // Increased buffer size for longer format
        int off = 0;
        
        // Get key mapping arrays
        const key_mapping_t* key_maps[6] = {mux1_keys, mux2_keys, mux3_keys, mux4_keys, mux5_keys, mux6_keys};
        
        // First, collect all ADC values indexed by [mux][channel]
        uint16_t adc_values[6][16];
        
        // Scan all MUXes quickly for voltage dump
        for (uint8_t mux = 0; mux < 6; mux++) {
            // Set MUX enable pins
            if (mux >= 3) {  // MUX4/5/6 need enable control
                setPinOutput(MUX4_EN); setPinOutput(MUX5_EN); setPinOutput(MUX6_EN);
                writePinHigh(MUX4_EN); writePinHigh(MUX5_EN); writePinHigh(MUX6_EN);
                if (mux == 3) writePinLow(MUX4_EN);
                else if (mux == 4) writePinLow(MUX5_EN);
                else if (mux == 5) writePinLow(MUX6_EN);
                wait_us(10);
            }

            for (uint8_t ch = 0; ch < 16; ch++) {
                // Skip GND channels (row 255)
                if (key_maps[mux][ch].row == 255) continue;
                
                // Set MUX channel
                writePin(MUX_S0, ch & 1);
                writePin(MUX_S1, (ch >> 1) & 1);
                writePin(MUX_S2, (ch >> 2) & 1);
                writePin(MUX_S3, (ch >> 3) & 1);
                wait_us(10);

                // Read appropriate ADC pin
                if (mux == 0) adc_values[mux][ch] = analogReadPin(MUX1_ADC_PIN);
                else if (mux == 1) adc_values[mux][ch] = analogReadPin(MUX2_ADC_PIN);
                else if (mux == 2) adc_values[mux][ch] = analogReadPin(MUX3_ADC_PIN);
                else adc_values[mux][ch] = analogReadPin(MUX456_ADC_PIN);
            }
        }
        
        // Output in the exact format from zuart.txt - organized by keyboard rows
        off += snprintf(buf + off, sizeof(buf) - off, "\n");
        
        // Define the row layout as in your zuart.txt file
        const char* row_formats[6][16] = {
            // Row 0: Function row
            {"Esc:   ", "F1:  ", "F2    ", "F3:  ", "F4:   ", "F5: ", "F6: ", "F7: ", "F8: ", "F9: ", "F10: ", "", "F12:   ", "Del: ", "", ""},
            // Row 1: Number row  
            {"`:     ", "1:   ", "2:    ", "3:   ", "4:    ", "5:  ", "6:  ", "7:  ", "8:  ", "9:  ", "0:   ", "-:     ", "=:   ", "", "Back: ", ""},
            // Row 2: QWERTY row
            {"Tab:   ", "Q:   ", "W:    ", "E:   ", "R:    ", "T:  ", "Y:  ", "U:  ", "I:  ", "O:  ", "P:   ", "[:     ", "]:   ", "", "Home: ", ""},
            // Row 3: ASDF row
            {"Caps:  ", "A:   ", "S:    ", "D:   ", "F:    ", "G:  ", "H:  ", "J:  ", "K:  ", "L:  ", ";:   ", "':     ", "Ent: ", "", "PgUp: ", ""},
            // Row 4: ZXCV row
            {"LShft: ", "Z:   ", "X:    ", "C:   ", "V:    ", "B:  ", "N:  ", "M:  ", ",:  ", ".:  ", "/:   ", "RShft: ", "↑:   ", "", "", ""},
            // Row 5: Bottom row
            {"Ctrl:  ", "Win: ", "RAlt: ", "", "", "", "", "                      Spc: ", "", "", "Alt:", "Fn: ", "          ", "←:     ", "↓:   ", "→:    "}
        };
        
        // Output each row
        for (uint8_t row = 0; row < 6; row++) {
            off += snprintf(buf + off, sizeof(buf) - off, "|");
            
            // Find keys in this row and output them with your exact formatting
            for (uint8_t col = 0; col < 16; col++) {
                bool found_key = false;
                for (uint8_t mux = 0; mux < 6 && !found_key; mux++) {
                    for (uint8_t ch = 0; ch < 16 && !found_key; ch++) {
                        if (key_maps[mux][ch].row == 255) continue;
                        if (key_maps[mux][ch].row == row && key_maps[mux][ch].col == col) {
                            if (strlen(row_formats[row][col]) > 0) {
                                if (key_maps[mux][ch].keycode == KC_SPC) {
                                    off += snprintf(buf + off, sizeof(buf) - off, "                      Spc: %04d                     |", adc_values[mux][ch]);
                                } else {
                                    off += snprintf(buf + off, sizeof(buf) - off, "%s%04d |", row_formats[row][col], adc_values[mux][ch]);
                                }
                            }
                            found_key = true;
                        }
                    }
                }
            }
            off += snprintf(buf + off, sizeof(buf) - off, "\n");
        }

        // Print to console output only
        console_printf("%s", buf);
        // If HID telemetry is enabled, send compact ADC blocks for the GUI
        if (telemetry_hid_enabled) {
            telemetry_dump_all_sensors_hid();
        }
        
        // Add a small delay to prevent console spam
        wait_ms(100);
    }
    
    // Clear matrix
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        current_matrix[row] = 0;
    }
    
    // Track raw A and D presses before SOCD cleaning
    bool raw_a_pressed = false;
    bool raw_d_pressed = false;
    
    // Debug output every 2000 scans to reduce spam
    bool debug_this_scan = (debug_enabled && (debug_counter % 2000 == 0));
    if (debug_this_scan) {
        debug_print("\n=== DEBUG SCAN %lu ===\n", debug_counter);
    }
    debug_counter++;

    // **LED GLITCH FIX: Reduce scan frequency to reduce power fluctuations**
    // Only do full ADC scan every 10th cycle to reduce interference with RGB LEDs and USB
    static uint8_t scan_divider = 0;
    scan_divider++;
    bool do_full_scan = (scan_divider % 10 == 0);
    
    // Always scan critical keys (A, D, common keys) but throttle others
    if (!do_full_scan) {
        // Quick scan - only check critical keys and skip heavy ADC work
        // Just update matrix based on existing key_pressed state
        for (uint8_t i = 0; i < 96; i++) {
            if (key_pressed[i]) {
                // Find which MUX and channel this key belongs to
                uint8_t mux_num = i / 16;
                uint8_t ch = i % 16;
                
                const key_mapping_t* key_map = NULL;
                switch(mux_num) {
                    case 0: key_map = &mux1_keys[ch]; break;
                    case 1: key_map = &mux2_keys[ch]; break;
                    case 2: key_map = &mux3_keys[ch]; break;
                    case 3: key_map = &mux4_keys[ch]; break;
                    case 4: key_map = &mux5_keys[ch]; break;
                    case 5: key_map = &mux6_keys[ch]; break;
                }
                
                if (key_map && key_map->row != 255 && key_map->col != 255) {
                    current_matrix[key_map->row] |= (1UL << key_map->col);
                    changed = true;
                }
            }
        }
        return changed;
    }

    // Ensure GP12 is configured as input with pullup (active low)
    setPinInputHigh(GP12);

    bool gp12_current = !readPin(GP12);

    /*
    // Debug raw states every 1000 scans
    static uint32_t gp0_debug_counter = 0;
    if (gp0_debug_counter++ % 1000 == 0) {
        uprintf("GP0 raw=%d GP12 raw=%d gp0=%d gp12=%d\n", (int)readPin(GP0), (int)readPin(GP12), (int)gp0_current, (int)gp12_current);
    }
    */

    // Handle GP12 single-press -> debug dump of ADCs (inline, no gotos)
    if (gp12_current && !gp12_last_state) {
        uint32_t now2 = timer_read32();
        console_printf("\n=== GP12 DEBUG BUTTON PRESSED === now=%lu last=%lu\n", now2, gp12_last_press);
        console_printf("Showing ALL 96 hall sensors in compact format (threshold=%d):\n", MAGNET_THRESHOLD);
        
        // Collect all 96 sensor readings first
        uint16_t all_sensors[96];
        
        for (uint8_t ch = 0; ch < 16; ch++) {
            select_mux_channel(ch);
            
            // MUX1
            uint32_t sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX1_ADC_PIN); wait_us(20); }
            all_sensors[ch] = (uint16_t)(sum / 4);
            
            // MUX2
            sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX2_ADC_PIN); wait_us(20); }
            all_sensors[16 + ch] = (uint16_t)(sum / 4);
            
            // MUX3
            sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX3_ADC_PIN); wait_us(20); }
            all_sensors[32 + ch] = (uint16_t)(sum / 4);
            
            // MUX4
            writePinLow(MUX4_EN); writePinHigh(MUX5_EN); writePinHigh(MUX6_EN);
            wait_us(100);
            sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
            all_sensors[48 + ch] = (uint16_t)(sum / 4);
            writePinHigh(MUX4_EN);
            
            // MUX5
            writePinHigh(MUX4_EN); writePinLow(MUX5_EN); writePinHigh(MUX6_EN);
            wait_us(100);
            sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
            all_sensors[64 + ch] = (uint16_t)(sum / 4);
            writePinHigh(MUX5_EN);
            
            // MUX6
            writePinHigh(MUX4_EN); writePinHigh(MUX5_EN); writePinLow(MUX6_EN);
            wait_us(100);
            sum = 0;
            for (uint8_t s = 0; s < 4; s++) { sum += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
            all_sensors[80 + ch] = (uint16_t)(sum / 4);
            writePinHigh(MUX6_EN);
        }
        
        // Now print all sensors in compact rows of 8
        for (uint8_t row = 0; row < 12; row++) {
            console_printf("S%02d-%02d: ", row*8, row*8+7);
            for (uint8_t col = 0; col < 8; col++) {
                uint8_t sensor_idx = row * 8 + col;
                if (sensor_idx < 96) {
                    console_printf("%04d ", all_sensors[sensor_idx]);
                }
            }
            console_printf("\n");
        }
        console_printf("=== END DEBUG DUMP ===\n\n");
        gp12_last_press = timer_read32();
    }

    // Recalibration via GP0 disabled (GP0 used for debug TX)
    // Keep GP12 debug button behavior
    gp12_last_state = gp12_current;

    // Normal path continues

    for (uint8_t ch = 0; ch < 16; ch++) {
        select_mux_channel(ch);
        
        // **LED GLITCH FIX: Reduce ADC samples from 4 to 2 for normal scanning**
        // Read MUX1 - reduced samples and faster timing
        uint32_t _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX1_ADC_PIN); wait_us(20); }
        uint16_t adc1 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx1 = ch;
        
        
        // Debug output for active channels
        if (debug_this_scan && mux1_keys[ch].keycode != KC_NO) {
            debug_print("MUX1 CH%d: ADC=%d, Threshold=%d, Key=%d\n", 
                        ch, adc1, MAGNET_THRESHOLD, mux1_keys[ch].keycode);
        }
        
        

        // Process MUX1 key with SIMPLE absolute threshold detection
        if (mux1_keys[ch].keycode != KC_NO && mux1_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc1 > MAGNET_THRESHOLD);

            // Detect raw A/D
            if (mux1_keys[ch].keycode == KC_A && should_press) raw_a_pressed = true;
            if (mux1_keys[ch].keycode == KC_D && should_press) raw_d_pressed = true;

            // Debug key state changes
            if (debug_this_scan && should_press != key_pressed[key_idx1]) {
                debug_print("MUX1 CH%d Key %d: %s (ADC=%d vs Thresh=%d)\n", 
                            ch, mux1_keys[ch].keycode, 
                            should_press ? "PRESS" : "RELEASE", adc1, MAGNET_THRESHOLD);
            }

            // Consecutive confirmation - increase needed confirmations to reduce false triggers
            uint8_t needed = 5; // Increased from 3 to 5 for better stability
            if (should_press) {
                press_count[key_idx1]++;
                release_count[key_idx1] = 0;
                if (press_count[key_idx1] >= needed && !key_pressed[key_idx1]) {
                    key_pressed[key_idx1] = true;
                    key_timer[key_idx1] = now;
                    press_count[key_idx1] = 0;
                    changed = true;
                }
            } else {
                release_count[key_idx1]++;
                press_count[key_idx1] = 0;
                if (release_count[key_idx1] >= needed && key_pressed[key_idx1]) {
                    key_pressed[key_idx1] = false;
                    key_timer[key_idx1] = now;
                    release_count[key_idx1] = 0;
                    changed = true;
                }
            }
            
            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx1] && mux1_keys[ch].row != 255) {
                current_matrix[mux1_keys[ch].row] |= (1UL << mux1_keys[ch].col);
            }
        }
        
        // **LED GLITCH FIX: Reduce ADC samples and add yield point**
        // Read MUX2 - reduced samples
        _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX2_ADC_PIN); wait_us(20); }
        uint16_t adc2 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx2 = 16 + ch;
        
        // Debug output for active channels
        if (debug_this_scan && mux2_keys[ch].keycode != KC_NO) {
            debug_print("MUX2 CH%d: ADC=%d, Threshold=%d, Key=%d\n", 
                        ch, adc2, MAGNET_THRESHOLD, mux2_keys[ch].keycode);
        }

        // Process MUX2 key with SIMPLE absolute threshold detection
        if (mux2_keys[ch].keycode != KC_NO && mux2_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc2 > MAGNET_THRESHOLD);

            // Detect raw A/D
            if (mux2_keys[ch].keycode == KC_A && should_press) raw_a_pressed = true;
            if (mux2_keys[ch].keycode == KC_D && should_press) raw_d_pressed = true;

            // Debug key state changes
            if (debug_this_scan && should_press != key_pressed[key_idx2]) {
                debug_print("MUX2 CH%d Key %d: %s (ADC=%d vs Thresh=%d)\n", 
                            ch, mux2_keys[ch].keycode, 
                            should_press ? "PRESS" : "RELEASE", adc2, MAGNET_THRESHOLD);
            }

            // Consecutive confirmation - same improved logic as MUX1
            uint8_t needed2 = 5; // Increased for better stability
            if (should_press) {
                press_count[key_idx2]++;
                release_count[key_idx2] = 0;
                if (press_count[key_idx2] >= needed2 && !key_pressed[key_idx2]) {
                    key_pressed[key_idx2] = true;
                    key_timer[key_idx2] = now;
                    press_count[key_idx2] = 0;
                    changed = true;
                }
            } else {
                release_count[key_idx2]++;
                press_count[key_idx2] = 0;
                if (release_count[key_idx2] >= needed2 && key_pressed[key_idx2]) {
                    key_pressed[key_idx2] = false;
                    key_timer[key_idx2] = now;
                    release_count[key_idx2] = 0;
                    changed = true;
                }
            }
            
            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx2] && mux2_keys[ch].row != 255) {
                current_matrix[mux2_keys[ch].row] |= (1UL << mux2_keys[ch].col);
            }
        }
        // **LED GLITCH FIX: Reduce ADC samples**
        // Read MUX3 - reduced samples  
        _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX3_ADC_PIN); wait_us(20); }
        uint16_t adc3 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx3 = 32 + ch;
        
        // Debug output for active channels
        if (debug_this_scan && mux3_keys[ch].keycode != KC_NO) {
            debug_print("MUX3 CH%d: ADC=%d, Threshold=%d, Key=%d\n", 
                        ch, adc3, MAGNET_THRESHOLD, mux3_keys[ch].keycode);
        }

        // Process MUX3 key with SIMPLE absolute threshold detection
        if (mux3_keys[ch].keycode != KC_NO && mux3_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc3 > MAGNET_THRESHOLD);

            // Detect raw A/D
            if (mux3_keys[ch].keycode == KC_A && should_press) raw_a_pressed = true;
            if (mux3_keys[ch].keycode == KC_D && should_press) raw_d_pressed = true;

            // Debug key state changes
            if (debug_this_scan && should_press != key_pressed[key_idx3]) {
                debug_print("MUX3 CH%d Key %d: %s (ADC=%d vs Thresh=%d)\n", 
                            ch, mux3_keys[ch].keycode, 
                            should_press ? "PRESS" : "RELEASE", adc3, MAGNET_THRESHOLD);
            }

            // Consecutive confirmation - same improved logic as MUX1/2
            uint8_t needed3 = 5; // Increased for better stability
            if (should_press) {
                press_count[key_idx3]++;
                release_count[key_idx3] = 0;
                if (press_count[key_idx3] >= needed3 && !key_pressed[key_idx3]) {
                    key_pressed[key_idx3] = true;
                    key_timer[key_idx3] = now;
                    press_count[key_idx3] = 0;
                    changed = true;
                }
            } else {
                release_count[key_idx3]++;
                press_count[key_idx3] = 0;
                if (release_count[key_idx3] >= needed3 && key_pressed[key_idx3]) {
                    key_pressed[key_idx3] = false;
                    key_timer[key_idx3] = now;
                    release_count[key_idx3] = 0;
                    changed = true;
                }
            }
            
            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx3] && mux3_keys[ch].row != 255) {
                current_matrix[mux3_keys[ch].row] |= (1UL << mux3_keys[ch].col);
            }
        }
        
        // **LED GLITCH FIX: Reduce ADC samples and MUX switching delays**
        // --- MUX4 (shared ADC on GP29) ---
        select_mux_channel(ch);
        // Enable only MUX4 (active low) - increased delay for stability
        writePinLow(MUX4_EN); writePinHigh(MUX5_EN); writePinHigh(MUX6_EN);
        wait_us(100); // Increased for USB stability
        _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
        uint16_t adc4 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx4 = 48 + ch;
        
        // Process MUX4 key with SIMPLE absolute threshold detection
        if (mux4_keys[ch].keycode != KC_NO && mux4_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc4 > MAGNET_THRESHOLD);

            // per-key debounce bump for noisy keys (none for mux4)
            uint8_t needed4 = 3;
            if (should_press) { press_count[key_idx4]++; release_count[key_idx4] = 0; if (press_count[key_idx4] >= needed4 && !key_pressed[key_idx4]) { key_pressed[key_idx4] = true; key_timer[key_idx4] = now; press_count[key_idx4] = 0; changed = true; } }
            else { release_count[key_idx4]++; press_count[key_idx4] = 0; if (release_count[key_idx4] >= needed4 && key_pressed[key_idx4]) { key_pressed[key_idx4] = false; key_timer[key_idx4] = now; release_count[key_idx4] = 0; changed = true; } }

            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx4] && mux4_keys[ch].row != 255) {
                current_matrix[mux4_keys[ch].row] |= (1UL << mux4_keys[ch].col);
            }
        }
        // **LED GLITCH FIX: Add yield point between MUX4 and MUX5**
        writePinHigh(MUX4_EN);
        
        // Brief yield to allow RGB updates
        if ((ch % 4) == 0) {
            wait_us(200); // Longer pause every 4 channels to let RGB update
        }

        // --- MUX5 (shared ADC on GP29) ---
        select_mux_channel(ch);
        writePinHigh(MUX4_EN); writePinLow(MUX5_EN); writePinHigh(MUX6_EN);
        wait_us(100); // Increased for USB stability
        _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
        uint16_t adc5 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx5 = 64 + ch;
        
        // Process MUX5 key with SIMPLE absolute threshold detection
        if (mux5_keys[ch].keycode != KC_NO && mux5_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc5 > MAGNET_THRESHOLD);

            uint8_t needed5 = 3;
            if (should_press) { press_count[key_idx5]++; release_count[key_idx5] = 0; if (press_count[key_idx5] >= needed5 && !key_pressed[key_idx5]) { key_pressed[key_idx5] = true; key_timer[key_idx5] = now; press_count[key_idx5] = 0; changed = true; } }
            else { release_count[key_idx5]++; press_count[key_idx5] = 0; if (release_count[key_idx5] >= needed5 && key_pressed[key_idx5]) { key_pressed[key_idx5] = false; key_timer[key_idx5] = now; release_count[key_idx5] = 0; changed = true; } }

            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx5] && mux5_keys[ch].row != 255) {
                current_matrix[mux5_keys[ch].row] |= (1UL << mux5_keys[ch].col);
            }
        }
        writePinHigh(MUX5_EN);

        // **LED GLITCH FIX: Add yield point between MUX5 and MUX6**  
        if ((ch % 4) == 2) {
            wait_us(200); // Another pause every 4 channels offset
        }

        // --- MUX6 (shared ADC on GP29) ---
        select_mux_channel(ch);
        writePinHigh(MUX4_EN); writePinHigh(MUX5_EN); writePinLow(MUX6_EN);
        wait_us(100); // Increased for USB stability
        _sum_adc = 0;
        for (uint8_t _s = 0; _s < 2; _s++) { _sum_adc += read_adc_pin(MUX456_ADC_PIN); wait_us(20); }
        uint16_t adc6 = (uint16_t)(_sum_adc / 2);
        uint8_t key_idx6 = 80 + ch;
        
        // Process MUX6 key with SIMPLE absolute threshold detection
        if (mux6_keys[ch].keycode != KC_NO && mux6_keys[ch].row != 255) {
            // Simple absolute threshold: magnet nearby = ADC reading drops below threshold
            bool should_press = (adc6 > MAGNET_THRESHOLD);

            uint8_t needed6 = 3;
            if (should_press) { press_count[key_idx6]++; release_count[key_idx6] = 0; if (press_count[key_idx6] >= needed6 && !key_pressed[key_idx6]) { key_pressed[key_idx6] = true; key_timer[key_idx6] = now; press_count[key_idx6] = 0; changed = true; } }
            else { release_count[key_idx6]++; press_count[key_idx6] = 0; if (release_count[key_idx6] >= needed6 && key_pressed[key_idx6]) { key_pressed[key_idx6] = false; key_timer[key_idx6] = now; release_count[key_idx6] = 0; changed = true; } }

            // HID registration is handled via matrix updates; do not call register_code directly here.
            
            // CRITICAL: Update matrix for QMK matrix scanning system
            if (key_pressed[key_idx6] && mux6_keys[ch].row != 255) {
                current_matrix[mux6_keys[ch].row] |= (1UL << mux6_keys[ch].col);
            }
        }
        writePinHigh(MUX6_EN);
        
    }
    
    // SOCD cleaning for A and D: only track which was last pressed; HID is handled by matrix
    if (raw_a_pressed && raw_d_pressed) {
        // Both pressed - keep only the last one pressed via a_was_last
        // (matrix updates already reflect key_pressed state)
    }
    
    // Update SOCD state tracking
    if (raw_a_pressed && !a_pressed) {
        a_was_last = true; // A was just pressed
    }
    if (raw_d_pressed && !d_pressed) {
        a_was_last = false; // D was just pressed
    }
    
    a_pressed = raw_a_pressed;
    d_pressed = raw_d_pressed;
    
    return changed;
}