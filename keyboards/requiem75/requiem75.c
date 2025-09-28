// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include "requiem75.h"

// --- SOCD (last-wins) handling for W/S and A/D at keyboard level ---
static bool w_physically_held = false;
static bool s_physically_held = false;
static bool a_physically_held = false;
static bool d_physically_held = false;

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    // Handle last-wins SOCD for W/S and A/D keys
    switch (keycode) {
        case KC_W:
            if (record->event.pressed) {
                w_physically_held = true;
                if (s_physically_held) {
                    // Conflict: unregister S, let W take priority (last-wins)
                    unregister_code(KC_S);
                }
                register_code(KC_W);
            } else {
                w_physically_held = false;
                unregister_code(KC_W);
                // If S is still held and no longer conflicting, restore it
                if (s_physically_held) {
                    register_code(KC_S);
                }
            }
            return false; // we've handled the key
        case KC_S:
            if (record->event.pressed) {
                s_physically_held = true;
                if (w_physically_held) {
                    // Conflict: unregister W, let S take priority (last-wins)
                    unregister_code(KC_W);
                }
                register_code(KC_S);
            } else {
                s_physically_held = false;
                unregister_code(KC_S);
                // If W is still held and no longer conflicting, restore it
                if (w_physically_held) {
                    register_code(KC_W);
                }
            }
            return false;
        case KC_A:
            if (record->event.pressed) {
                a_physically_held = true;
                if (d_physically_held) {
                    // Conflict: unregister D, let A take priority (last-wins)
                    unregister_code(KC_D);
                }
                register_code(KC_A);
            } else {
                a_physically_held = false;
                unregister_code(KC_A);
                // If D is still held and no longer conflicting, restore it
                if (d_physically_held) {
                    register_code(KC_D);
                }
            }
            return false;
        case KC_D:
            if (record->event.pressed) {
                d_physically_held = true;
                if (a_physically_held) {
                    // Conflict: unregister A, let D take priority (last-wins)
                    unregister_code(KC_A);
                }
                register_code(KC_D);
            } else {
                d_physically_held = false;
                unregister_code(KC_D);
                // If A is still held and no longer conflicting, restore it
                if (a_physically_held) {
                    register_code(KC_A);
                }
            }
            return false;
        default:
            break;
    }
    
    // Call the user-level process_record function for all other keys
    return process_record_user(keycode, record);
}