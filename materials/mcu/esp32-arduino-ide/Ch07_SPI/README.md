# Ch07_SPI

## Purpose
SPI basics, shift registers, MAX7219, MCP3008, SD card, RC522 and multi-device SPI systems.

## Subfolders
- Ch07_SPI_1_Simple - 10 examples
- Ch07_SPI_2_Average - 10 examples
- Ch07_SPI_3_Advanced - 10 examples

## Typical Pins
Typical SPI bus: SCK=18, MISO=19, MOSI=23. CS varies by module, often GPIO5, 15, 27.

## Libraries
SPI, SD, MFRC522 depending on lesson.

## What To Connect
74HC595, MAX7219, MCP3008, SD module, RC522.

## ESP32-WROOM Notes
GPIO5 is convenient as CS but it is also a boot strapping pin, so keep attached circuits simple during boot.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
