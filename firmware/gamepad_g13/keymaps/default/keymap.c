// SPDX-License-Identifier: GPL-2.0-or-later
#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_1,    KC_2, KC_3,   KC_4, KC_5,
        KC_Q,    KC_E, KC_R,   KC_T, KC_Y,
        KC_F,    KC_G, KC_SPC, KC_H, KC_J,
        KC_LSFT, KC_Z, KC_X,   KC_C, KC_V,
        KC_LCTL, KC_B, KC_N,   KC_M, KC_TAB,
        KC_W, KC_A, KC_S, KC_D
    )
};
