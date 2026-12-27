# Ch06 UART

## Goal

- serial links, command channels, device communication, half/full duplex ideas

## Typical Pins

- common extra UART pins: `TX = GPIO17`, `RX = GPIO16`
- USB serial usually shares the main REPL/console path

## Main Modules

- `machine.UART`
- `time`

## What To Connect

- PC serial monitor
- another ESP32
- GSM, GPS, RFID, MP3 or other UART modules in the devices subfolder

## Notes

- keep REPL conflicts in mind when teaching UART on the main console
- prefer `UART(2)` for classroom device labs
