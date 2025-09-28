// SHEGO75 Wiring

    // MUX Wiring

    // MUX Select Pins
    #define MUX_A0 GP11
    #define MUX_A1 GP12
    #define MUX_A2 GP13
    #define MUX_A3 GP14
    #define MUX_A4 GP15
    // MUX Chip Select Pins
    #define MUX_CS1 GP18
    #define MUX_CS2 GP19
    #define MUX_CS3 GP10
    
    #define MUX_WR GP22     // MUX Write-Read Pin
    
    #define RGB_PIN GP17    // RGB Pin

    #define ENC_A_CLK GP5
    #define ENC_B_DT GP6
    #define ENC_SW GP4

    #define MUX1_ADC GP26 //ADC0
    #define MUX2_ADC GP27 //ADC1
    #define MUX3_ADC GP28 //ADC2

// MUX Channel Wiring (ADG732)

//MUX1

// Enum for indexing by key name
typedef enum {
    KEY_F3, KEY_18_3, KEY_F2, KEY_F1, KEY_17_2, KEY_Esc, KEY_W, KEY_F4,
    KEY_16_1, KEY_Grave, KEY_Q, KEY_Tab, KEY_CapsLock, KEY_ShiftL, KEY_A, KEY_Ctrl,
    KEY_E, KEY_19_4, KEY_R, KEY_20_5, KEY_G, KEY_B, KEY_F, KEY_Space,
    KEY_D, KEY_V, KEY_C, KEY_AltL, KEY_Win, KEY_X, KEY_Z, KEY_S,
    KEY_COUNT
} key_id_t;

// Struct for channel reference data
typedef struct {
    uint8_t sensor;       // e.g., 1–81 for HE1–HE81
    const char *key;      // e.g., "F3", "Esc"
} mux1_ref_t;


// MUX1 reference table
const mux1_ref_t mux1_channels[33] = {      // index 0 unused for simplicity
    [1]  = {  4,  "F3"           },    // Channel 1 → HE4 → F3
    [2]  = { 18,  "3"            },    // Channel 2 → HE18 → 3
    [3]  = {  3,  "F2"           },    // Channel 3 → HE3 → F2
    [4]  = {  2,  "F1"           },    // Channel 4 → HE2 → F1
    [5]  = { 17,  "2"            },    // Channel 5 → HE17 → 2
    [6]  = {  1,  "Esc"          },    // Channel 6 → HE1 → Esc
    [7]  = { 32,  "W"            },    // Channel 7 → HE32 → W
    [8]  = {  5,  "F4"           },    // Channel 8 → HE5 → F4
    [9]  = { 16,  "1"            },    // Channel 9 → HE16 → 1
    [10] = { 15,  "Grave"        },    // Channel 10 → HE15 → Grave
    [11] = { 31,  "Q"            },    // Channel 11 → HE31 → Q
    [12] = { 30,  "Tab"          },    // Channel 12 → HE30 → Tab
    [13] = { 45,  "CapsLock"     },    // Channel 13 → HE45 → CapsLock
    [14] = { 59,  "ShiftL"       },    // Channel 14 → HE59 → ShiftL
    [15] = { 46,  "A"            },    // Channel 15 → HE46 → A
    [16] = { 72,  "Ctrl"         },    // Channel 16 → HE72 → Ctrl
    [17] = { 33,  "E"            },    // Channel 17 → HE33 → E
    [18] = { 19,  "4"            },    // Channel 18 → HE19 → 4
    [19] = { 34,  "R"            },    // Channel 19 → HE34 → R
    [20] = { 20,  "5"            },    // Channel 20 → HE20 → 5
    [21] = { 50,  "G"            },    // Channel 21 → HE50 → G
    [22] = { 64,  "B"            },    // Channel 22 → HE64 → B
    [23] = { 49,  "F"            },    // Channel 23 → HE49 → F
    [24] = { 75,  "Space"        },    // Channel 24 → HE75 → Space
    [25] = { 48,  "D"            },    // Channel 25 → HE48 → D
    [26] = { 63,  "V"            },    // Channel 26 → HE63 → V
    [27] = { 62,  "C"            },    // Channel 27 → HE62 → C
    [28] = { 74,  "AltL"         },    // Channel 28 → HE74 → AltL
    [29] = { 73,  "Win"          },    // Channel 29 → HE73 → Win
    [30] = { 61,  "X"            },    // Channel 30 → HE61 → X
    [31] = { 60,  "Z"            },    // Channel 31 → HE60 → Z
    [32] = { 47,  "S"            },    // Channel 32 → HE47 → S
};

typedef struct {
    uint8_t sensor;
    const char *key;
} mux2_ref_t;

const mux2_ref_t mux2_channels[33] = {   // index 0 unused for simplicity
    [1]  = {  8,  "F7"           },
    [2]  = { 22,  "7"            },
    [3]  = {  7,  "F6"           },
    [4]  = { 21,  "6"            },
    [5]  = { 36,  "Y"            },
    [6]  = { 23,  "8"            },
    [7]  = {  6,  "F5"           },
    [8]  = { 35,  "T"            },
    [9]  = { 65,  "N"            },
    [10] = { 66,  "M"            },
    [11] = { 76,  "AltR"         },
    [12] = { 67,  "Comma"        },
    [13] = { 51,  "H"            },
    [14] = {  0,  NULL           },  // Unused → GND
    [15] = {  0,  NULL           },  // Unused → GND
    [16] = {  0,  NULL           },  // Unused → GND
    [17] = { 37,  "U"            },
    [18] = { 38,  "I"            },
    [19] = { 24,  "9"            },
    [20] = { 39,  "O"            },
    [21] = { 25,  "0"            },
    [22] = { 40,  "P"            },
    [23] = { 26,  "Minus"        },
    [24] = { 41,  "LeftBracket"  },
    [25] = {  0,  NULL           },  // Unused → GND
    [26] = { 53,  "K"            },
    [27] = { 68,  "Period"       },
    [28] = { 52,  "J"            },
    [29] = {  0,  NULL           },  // Unused → GND
    [30] = {  0,  NULL           },  // Unused → GND
    [31] = {  0,  NULL           },  // Unused → GND
    [32] = {  0,  NULL           },  // Unused → GND
};

typedef struct {
    uint8_t sensor;
    const char *key;
} mux3_ref_t;

const mux3_ref_t mux3_channels[33] = {  // index 0 unused, 1–32 = physical channels
    [1]  = { 14,  "Del"          },
    [2]  = { 13,  "F12"          },
    [3]  = { 12,  "F11"          },
    [4]  = { 11,  "F10"          },
    [5]  = { 10,  "F9"           },
    [6]  = {  9,  "F8"           },
    [7]  = { 27,  "Equals"       },
    [8]  = { 42,  "RightBracket" },
    [9]  = { 54,  "L"            },
    [10] = { 55,  "Semicolon"    },
    [11] = { 56,  "Quote"        },
    [12] = { 69,  "Slash"        },
    [13] = {  0,  NULL           },  // Unused → GND
    [14] = {  0,  NULL           },  // Unused → GND
    [15] = {  0,  NULL           },  // Unused → GND
    [16] = {  0,  NULL           } ,  // Unused → GND
    [17] = { 29,  "Home"         },
    [18] = { 44,  "PgUp"         },
    [19] = { 58,  "PgDn"         },
    [20] = {  0,  NULL           },  // Unused → GND
    [21] = { 61,  "ArrowRight"   },
    [22] = { 71,  "ArrowUp"      },
    [23] = { 80,  "ArrowDown"    },
    [24] = { 43,  "Backslash"    },
    [25] = { 57,  "Enter"        },
    [26] = { 28,  "Backspace"    },
    [27] = { 79,  "ArrowLeft"    },
    [28] = { 78,  "CtrlR"        },
    [29] = { 70,  "ShiftR"       },
    [30] = { 77,  "Fn"           },
    [31] = {  0,  NULL           },  // Unused → GND
    [32] = {  0,  NULL           },  // Unused → GND
};

