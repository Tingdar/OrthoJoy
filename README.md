# OrthoJoy

OrthoJoy is een bedrade ortholineaire gamingkeypad met 24 MX-toetsen en een KY-023-duimjoystick. De joystick stuurt standaard WASD. De gefotografeerde uitvoering is handbedraad en gebruikt een ATmega32U4 Pro Micro op 5 V / 16 MHz.

![OrthoJoy van voren](docs/photos/front.jpeg)

[Binnenkant](docs/photos/inside.jpeg) · [Zijkant](docs/photos/side.jpeg)

| Onderdeel | Map |
| --- | --- |
| FreeCAD-behuizing, DXF en Ergogen-layout | [cad](cad) |
| KiCad-ontwerp voor PCB en switchplate (in ontwikkeling) | [hardware](hardware) |
| Eerste gefabriceerde PCB-revisie | [OrthoJoy Rev 1](hardware/rev1) |
| QMK- en Vial-broncode, HEX-bestanden en pinout | [firmware](firmware/README.md) |

## KiCad (in ontwikkeling)

De PCB en switchplate van de huidige versie zijn werk in uitvoering. De foto’s tonen het handbedrade prototype.

Open de PCB en switchplate via hun eigen `.kicad_pro`-bestand. De projecttabellen verwijzen naar de bibliotheken in `hardware/libraries`. Het 3D-model van de Pro Micro ontbreekt. Voor 3D-previews van losse footprints in de bibliotheekeditor kun je de KiCad-padvariabele `ORTHOJOY_LIBRARIES` naar `hardware/libraries` laten wijzen.

## Firmware

Gebruik voor de gefotografeerde uitvoering de **16 MHz**-firmware. Raadpleeg de [firmware-instructies](firmware/README.md) voor de pinout, Vial en het flashen.
