# Ch07 SPI

## Goal

- SPI basics, chip select logic, external displays, shift registers, ADCs, storage and RFID

## Typical Pins

- `SCK = GPIO18`
- `MISO = GPIO19`
- `MOSI = GPIO23`
- common `CS = GPIO5`

## Main Modules

- `machine.SPI`
- `machine.Pin`
- `time`

## What To Connect

- `74HC595`
- `MAX7219`
- `MCP3008`
- SD card module
- `RC522`

## Notes

- one SPI bus can serve multiple devices with separate `CS` lines
- confirm voltage compatibility before class
