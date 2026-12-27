# Ch09 OneWire

## Goal

- OneWire bus basics, DS18B20 temperature reading, multiple sensors, filtering and thermostats

## Typical Pins

- default teaching pin: `GPIO4`

## Main Modules

- `onewire`
- `ds18x20`
- `machine.Pin`
- `time`

## What To Connect

- `DS18B20`
- `4.7k` pull-up resistor
- optionally multiple sensors on one bus

## Notes

- great chapter for showing bus addressing and shared-wire communication
- always keep the pull-up resistor in the hardware checklist
