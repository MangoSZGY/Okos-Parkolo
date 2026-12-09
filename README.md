# Okos parkolóhely-rendszer (Arduino Uno – Wokwi)

Két parkolóhely (**A1**, **A2**) állapotát kezelő, `millis()`-alapú pergésmentesített Arduino Uno projekt `16x2` I2C LCD kijelzővel, állapot- és `TELTHÁZ` LED-ekkel, valamint `9600` baud-os Serial Monitor visszajelzéssel.

## Lábkiosztás (Arduino Uno)
- **A1 hely:** gomb `D2` (`GND`-re, `INPUT_PULLUP`), zöld LED `D3` (`220 Ω` -> `GND`), piros LED `D4` (`220 Ω` -> `GND`)
- **A2 hely:** gomb `D5` (`GND`-re, `INPUT_PULLUP`), zöld LED `D6` (`220 Ω` -> `GND`), piros LED `D7` (`220 Ω` -> `GND`)
- **TELTHÁZ LED:** sárga LED `D8` (`220 Ω` -> `GND`), ha mindkét hely foglalt (`0/2`)
- **16x2 I2C LCD:** `SDA -> A4`, `SCL -> A5`, `VCC -> 5V`, `GND -> GND` (`LiquidCrystal I2C` könyvtár)

## Wokwi szimuláció
- Projekt link: (https://wokwi.com/projects/482851403200189441)  /2026.12.09./
