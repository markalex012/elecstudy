# Ch17 FileSystem

## Goal

- files, folders, logs, CSV output, saved settings and persistent local state

## Typical Pins

- no dedicated pins required
- optional connected sensors depend on the lesson that feeds the log files

## Main Modules

- `os`
- built-in `open`
- `time`

## What To Connect

- ESP32-WROOM board only for basic file lessons
- optional ADC sensors, WiFi, UART or other modules for logging projects

## Notes

- this is the MicroPython counterpart to the persistence role filled by `Preferences/NVS` in Arduino IDE
- a very useful chapter before web, async and final projects
