# OrthoJoy · QMK en Vial

Voor de handbedrade 5×5-matrix en KY-023 op een ATmega32U4 Pro Micro met Caterina. De matrix bevat 24 MX-switches. De joystickklik op B5 vult positie R5C5 in de firmware.

| Signaal | Pro Micro | QMK |
|---|---|---|
| R1–R5 | 4, 5, 6, 7, 8 | D4, C6, D7, E6, B4 |
| C1–C5 | 10, 14, 15, 16, A2 | B6, B3, B1, B2, F5 |
| VRx / VRy | A0 / A1 | F7 / F6 |
| SW | 9 | B5 |
| KY-023 voeding | VCC / GND | |

De standaard is `COL2ROW` (diodes met de streep naar de rij). Zit de streep naar de kolom, wijzig dan `diode_direction` in `gamepad_g13/keyboard.json` naar `ROW2COL` en bouw opnieuw. De joystickklik gebruikt een interne pull-up en verwacht dat SW bij indrukken met GND wordt verbonden.

## Toetsen

| Rij | C1 | C2 | C3 | C4 | C5 |
|---|---|---|---|---|---|
| 1 | 1 | 2 | 3 | 4 | 5 |
| 2 | Q | E | R | T | Y |
| 3 | F | G | Spatie | H | J |
| 4 | Linker Shift | Z | X | C | V |
| 5 | Linker Ctrl | B | N | M | Tab (joystickklik) |

Standaard stuurt de joystick WASD als ingedrukte toetsen. Laat de stick los bij het aansluiten van USB zodat de firmware zijn middenpositie kan uitlezen. Beweegt een as omgekeerd, wissel het teken van de bijbehorende `STICK_X_DIRECTION` of `STICK_Y_DIRECTION` in `config.h` en bouw opnieuw. Pinnen 2 en 3 zijn vrij voor het toekomstige LCD.

## Flashen

Kies de HEX die overeenkomt met de **klokfrequentie** van je bord. Standaard Pro Micro-varianten zijn 5 V/16 MHz en 3,3 V/8 MHz. Controleer het opschrift of de gemeten VCC als je de variant nog niet weet.

Voer bijvoorbeeld vanuit deze map het volgende uit voor 16 MHz (gebruik voor 8 MHz `gamepad-g13-8mhz.hex`):

```bash
qmk flash -bl avrdude gamepad-g13-16mhz.hex
```

Breng daarna op de Pro Micro kort **RST** en **GND** samen om Caterina te starten. Bij een bootloader met een korte wachttijd kan tweemaal kort resetten nodig zijn.

## Opnieuw bouwen

Kopieer de bronmap vanuit de OrthoJoy-projectmap naar je QMK-checkout:

```bash
cp -a firmware/gamepad_g13 ~/qmk_firmware/keyboards/
cd ~/qmk_firmware
make gamepad_g13:default
```

Voor 8 MHz doe je eerst `make clean` en bouw je met `make gamepad_g13:default F_CPU=8000000`. QMK schrijft in beide gevallen `gamepad_g13_default.hex`. Voeg op de hier gebruikte QMK-checkout zo nodig `EXTRAFLAGS=-Wno-error=unused-but-set-variable` toe als AVR-GCC stopt op de bestaande LUFA-waarschuwing over `ConfigSuccess`.

## Vial

De Vial-versie ondersteunt vier lagen. De 24 MX-toetsen, de joystickklik en de vier joystickrichtingen zijn per laag aanpasbaar in Vial. Het richtingskruis rechts naast de toetsen start met W, A, S en D. Sla je huidige indeling in Vial op vóór het flashen. De nieuwe matrix heeft een extra virtuele rij, waardoor de firmware de opgeslagen keymap opnieuw initialiseert. De standaardpinout en de dioderichting zijn dezelfde als in de gewone QMK-versie.

Flash vanuit deze map met:

```bash
qmk flash -bl avrdude gamepad-g13-vial-16mhz.hex
```

Gebruik voor een Pro Micro op 8 MHz `gamepad-g13-vial-8mhz.hex`. Start Caterina met RST en GND. Voor functies waarvoor Vial om ontgrendeling vraagt, hou je de fysieke toetsen **rechtsboven** en **linksonder** ingedrukt wanneer Vial die aanduidt.

Bouw de Vial-keymap vanuit je **Vial-QMK**-checkout met `make gamepad_g13:vial` nadat je dezelfde bronmap naar de map `keyboards/` van die checkout hebt gekopieerd. Gebruik na een schone build `F_CPU=8000000` voor de 8 MHz-versie. Op de gebruikte Vial-QMK-checkout met de lokale AVR-GCC werd gebouwd met `EXTRAFLAGS='-include avr/io.h -Wno-error=unused-but-set-variable'`.

De opties QMK Settings, Tap Dance, Combo en Key Override zijn in deze build uitgeschakeld. Gewone toets- en laagwijzigingen blijven beschikbaar.
