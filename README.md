# OrthoJoy

OrthoJoy is a wired ortholinear gaming keypad with 24 MX keys and a KY-023 thumb joystick. The joystick sends WASD by default. The photographed build is handwired and uses a 5 V / 16 MHz ATmega32U4 Pro Micro.

![OrthoJoy front view](docs/photos/front.jpeg)

[Inside](docs/photos/inside.jpeg) · [Side view](docs/photos/side.jpeg)

| Component | Folder |
| --- | --- |
| FreeCAD case, DXF and Ergogen layout | [cad](cad) |
| KiCad PCB and switch plate design (work in progress) | [hardware](hardware) |
| First fabricated PCB revision | [OrthoJoy Rev 1](hardware/rev1) |
| QMK and Vial source code, HEX files and pinout | [firmware](firmware/README.md) |

## KiCad (work in progress)

The PCB and switch plate for the current version are still in development. The photos show the handwired prototype.

Open the PCB and switch plate using their respective `.kicad_pro` files. The project library tables point to `hardware/libraries`. The Pro Micro 3D model is missing. To preview individual footprints in the library editor, set the KiCad path variable `ORTHOJOY_LIBRARIES` to the location of `hardware/libraries`.

## Firmware

Use the **16 MHz** firmware for the photographed build. See the [firmware instructions](firmware/README.md) for the pinout, Vial and flashing.
