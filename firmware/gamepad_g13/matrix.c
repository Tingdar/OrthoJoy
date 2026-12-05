// SPDX-License-Identifier: GPL-2.0-or-later
#include "quantum.h"
#include "matrix.h"
#include "analog.h"
#include "wait.h"

#define SWITCH_ROWS (MATRIX_ROWS - 1)

static int16_t center_x;
static int16_t center_y;
static int8_t x_direction;
static int8_t y_direction;

static int8_t axis_direction(int16_t offset, int8_t previous) {
    if (offset >= STICK_PRESS_THRESHOLD || (previous > 0 && offset > STICK_RELEASE_THRESHOLD)) {
        return 1;
    }
    if (offset <= -STICK_PRESS_THRESHOLD || (previous < 0 && offset < -STICK_RELEASE_THRESHOLD)) {
        return -1;
    }
    return 0;
}

static matrix_row_t read_stick_directions(void) {
    const int16_t x = (analogReadPin(STICK_X_PIN) - center_x) * STICK_X_DIRECTION;
    const int16_t y = (analogReadPin(STICK_Y_PIN) - center_y) * STICK_Y_DIRECTION;
    x_direction = axis_direction(x, x_direction);
    y_direction = axis_direction(y, y_direction);

    // Virtual row, ordered Up, Left, Down, Right.
    return ((y_direction < 0) << 0) | ((x_direction < 0) << 1) |
           ((y_direction > 0) << 2) | ((x_direction > 0) << 3);
}

static const pin_t row_pins[MATRIX_ROWS] = MATRIX_ROW_PINS;
static const pin_t col_pins[MATRIX_COLS] = MATRIX_COL_PINS;

void matrix_init_custom(void) {
    for (uint8_t row = 0; row < SWITCH_ROWS; ++row) {
        gpio_set_pin_input_high(row_pins[row]);
    }
    for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
        gpio_set_pin_input_high(col_pins[col]);
    }
    gpio_set_pin_input_high(STICK_SWITCH_PIN);
    // Leave the stick centered while plugging in USB.
    center_x = analogReadPin(STICK_X_PIN);
    center_y = analogReadPin(STICK_Y_PIN);
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
#if DIODE_DIRECTION == COL2ROW
    const pin_t *drive_pins = row_pins;
    const pin_t *read_pins = col_pins;
    const uint8_t drive_count = SWITCH_ROWS;
    const uint8_t read_count = MATRIX_COLS;
#elif DIODE_DIRECTION == ROW2COL
    const pin_t *drive_pins = col_pins;
    const pin_t *read_pins = row_pins;
    const uint8_t drive_count = MATRIX_COLS;
    const uint8_t read_count = SWITCH_ROWS;
#else
#    error "Set diode_direction to COL2ROW or ROW2COL"
#endif

    matrix_row_t scanned[MATRIX_ROWS] = {0};
    for (uint8_t drive = 0; drive < drive_count; ++drive) {
        // Preload LOW before enabling the output to avoid driving the line HIGH.
        gpio_write_pin_low(drive_pins[drive]);
        gpio_set_pin_output(drive_pins[drive]);
        matrix_output_select_delay();

        bool pressed = false;
        for (uint8_t sense = 0; sense < read_count; ++sense) {
            if (!gpio_read_pin(read_pins[sense])) {
                pressed = true;
#if DIODE_DIRECTION == COL2ROW
                scanned[drive] |= (matrix_row_t)1 << sense;
#else
                scanned[sense] |= (matrix_row_t)1 << drive;
#endif
            }
        }
        gpio_set_pin_input_high(drive_pins[drive]);
        matrix_output_unselect_delay(drive, pressed);
    }

    // R5C5 has no MX switch. Feed the joystick click through QMK's matrix debounce.
    const matrix_row_t click_mask = (matrix_row_t)1 << 4;
    scanned[4] &= ~click_mask;
    if (!gpio_read_pin(STICK_SWITCH_PIN)) {
        scanned[4] |= click_mask;
    }

    scanned[SWITCH_ROWS] = read_stick_directions();

    bool changed = false;
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        if (current_matrix[row] != scanned[row]) {
            current_matrix[row] = scanned[row];
            changed = true;
        }
    }
    return changed;
}
