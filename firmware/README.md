# OrthoJoy · QMK and Vial

This firmware is for the handwired 5×5 matrix and KY-023 on an ATmega32U4 Pro Micro with the Caterina bootloader. The matrix contains 24 MX switches. The joystick click on B5 occupies position R5C5 in the firmware.

| Signal | Pro Micro | QMK |
|---|---|---|
| R1–R5 | 4, 5, 6, 7, 8 | D4, C6, D7, E6, B4 |
| C1–C5 | 10, 14, 15, 16, A2 | B6, B3, B1, B2, F5 |
| VRx / VRy | A0 / A1 | F7 / F6 |
| SW | 9 | B5 |
| KY-023 power | VCC / GND | |

The default is `COL2ROW` (diode stripe toward the row). If the stripe faces the column, change `diode_direction` in `gamepad_g13/keyboard.json` to `ROW2COL` and rebuild. The joystick click uses an internal pull-up and expects SW to connect to GND when pressed.

## Default keys

| Row | C1 | C2 | C3 | C4 | C5 |
|---|---|---|---|---|---|
| 1 | 1 | 2 | 3 | 4 | 5 |
| 2 | Q | E | R | T | Y |
| 3 | F | G | Space | H | J |
| 4 | Left Shift | Z | X | C | V |
| 5 | Left Ctrl | B | N | M | Tab (joystick click) |

By default, the joystick sends WASD as held keys. Leave the stick centered when connecting USB so the firmware can read its resting position. If an axis is inverted, reverse the sign of the corresponding `STICK_X_DIRECTION` or `STICK_Y_DIRECTION` in `config.h` and rebuild. Pins 2 and 3 are free for a future LCD.

## Flashing

Choose the HEX file that matches your board's **clock frequency**. Standard Pro Micro variants are 5 V / 16 MHz and 3.3 V / 8 MHz. If you are unsure which you have, check the board markings or measure VCC.

From this directory, run the following for 16 MHz. For 8 MHz, use `gamepad-g13-8mhz.hex`.

```bash
qmk flash -bl avrdude gamepad-g13-16mhz.hex
```

Briefly short **RST** to **GND** on the Pro Micro to start Caterina. If the bootloader window is short, you may need to reset twice in quick succession.

## Building from source

From the OrthoJoy project root, copy the source directory into your QMK checkout and build it.

```bash
cp -a firmware/gamepad_g13 ~/qmk_firmware/keyboards/
cd ~/qmk_firmware
make gamepad_g13:default
```

For 8 MHz, run `make clean` first, then build with `make gamepad_g13:default F_CPU=8000000`. Both builds produce `gamepad_g13_default.hex`. If AVR-GCC stops on the existing LUFA warning about `ConfigSuccess`, add `EXTRAFLAGS=-Wno-error=unused-but-set-variable` to the build command.

## Vial

The Vial build supports four layers. The 24 MX keys, joystick click and four joystick directions can be remapped on each layer. The directional pad to the right of the keys defaults to W, A, S and D. Save your current Vial layout before flashing. The extra virtual matrix row causes the firmware to reinitialize the stored keymap. The default pinout and diode direction match the standard QMK build.

From this directory, run:

```bash
qmk flash -bl avrdude gamepad-g13-vial-16mhz.hex
```

For an 8 MHz Pro Micro, use `gamepad-g13-vial-8mhz.hex`. Start Caterina by shorting RST to GND. When Vial prompts you to unlock the keypad, hold the physical **top-right** and **bottom-left** keys.

To build the Vial keymap, copy the same source directory into `keyboards/` in your **Vial-QMK** checkout and run `make gamepad_g13:vial`. For 8 MHz, clean the build first and add `F_CPU=8000000`. The build on the original Vial-QMK checkout with local AVR-GCC used `EXTRAFLAGS='-include avr/io.h -Wno-error=unused-but-set-variable'`.

This build disables QMK Settings, Tap Dance, Combo and Key Override. Key and layer remapping remain available.
