# Ch16_Preferences_EEPROM_NVS

## Purpose
Persistent values, saved settings, passwords, profiles, brightness and servo memory.

## Subfolders
- Ch16_Preferences_EEPROM_NVS_1_Simple - 10 examples
- Ch16_Preferences_EEPROM_NVS_2_Average - 10 examples
- Ch16_Preferences_EEPROM_NVS_3_Advanced - 10 examples

## Typical Pins
Usually no strict pin requirement beyond the attached peripheral of the example.

## Libraries
Preferences, sometimes ESP32Servo or OLED/LCD libraries.

## What To Connect
ESP32 board; optional LED/servo/display for visible persistence demos.

## ESP32-WROOM Notes
Preferences/NVS is the recommended storage baseline on ESP32; treat EEPROM-style habits as legacy unless needed for comparison.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
