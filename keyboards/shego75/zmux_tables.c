#include "zmux_tables.h"

// Sensor numbers mapped visually like the keyboard layout
// Each line = one row on the keyboard
const char *sensor_names[KEY_COUNT + 1] = {
    // Row 1 (Esc + F keys) - 15 keys
    NULL, "Esc", "F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12", "Del", // 15 keys
    // Row 2 (Numbers + Backspace) - 15 keys
    "Grave", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "Minus", "Equals", "Backspace", "Home", // 15 keys
    // Row 3 (Tab + QWERTY) - 15 keys
    "Tab", "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "LeftBracket", "RightBracket", "Backslash", "PgUp", // 15 keys
    // Row 4 (Caps + ASDF...) - 14 keys
    "CapsLock", "A", "S", "D", "F", "G", "H", "J", "K", "L", "Semicolon", "Quote", "Enter", "PgDn", // 14 keys
    // Row 5 (Shift + ZXCV...) - 13 keys
    "L_Shift", "Z", "X", "C", "V", "B", "N", "M", "Comma", "Period", "Slash", "R_Shift", "Up", // 13 keys
    // Row 6 (Ctrl + Win + Alt + Space + Arrows) - 10 keys
    "L_Ctrl", "Win", "L_Alt", "Space", "R_Alt", "Fn", "R_Ctrl", "Left", "Down", "Right" // 10 keys
};

