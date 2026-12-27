# Ch07_SPI

## Purpose
SPI basics, shift registers, MAX7219, MCP3008, SD card, RC522 and multi-device SPI systems.

## Subfolders
- Ch07_SPI_1_Simple - 10 examples
- Ch07_SPI_2_Average - 10 examples
- Ch07_SPI_3_Advanced - 10 examples

## Typical Pins
Uno SPI pins: D10 SS, D11 MOSI, D12 MISO, D13 SCK.

## Libraries
SPI, SD, MFRC522 depending on lesson.

## What To Connect
74HC595, MAX7219, MCP3008, SD module, RC522.

## Arduino Uno Notes
This chapter is very natural on Uno because SPI pins are fixed and well-documented.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
