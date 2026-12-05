// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#define STICK_X_PIN F7
#define STICK_Y_PIN F6
#define STICK_SWITCH_PIN B5

// 1 means increasing ADC values send D (X) or S (Y). Set to -1 to reverse an axis.
#define STICK_X_DIRECTION -1
#define STICK_Y_DIRECTION -1

#define STICK_PRESS_THRESHOLD 180
#define STICK_RELEASE_THRESHOLD 120
