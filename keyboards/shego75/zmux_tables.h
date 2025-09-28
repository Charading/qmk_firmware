#ifndef MUX_TABLES_H
#define MUX_TABLES_H

#include <stddef.h>  // for NULL
#include <stdint.h>  // for uint8_t
#include "shego75.h" // for KEY_COUNT and other definitions

// Struct for each channel entry
typedef struct {
    uint8_t sensor;      // Sensor number (HE#)
    const char *key;     // Key name ("F1", "A", etc.)
} mux16_ref_t;

// Extern declarations for each MUX table
extern const char *sensor_names[KEY_COUNT + 1]; // +1 for NULL at index 0
extern const mux16_ref_t mux1_channels[33];
extern const mux16_ref_t mux2_channels[33];
extern const mux16_ref_t mux3_channels[33];
extern const mux16_ref_t mux4_channels[17];
extern const mux16_ref_t mux5_channels[17];
extern const mux16_ref_t mux6_channels[17];

#endif // MUX_TABLES_H
