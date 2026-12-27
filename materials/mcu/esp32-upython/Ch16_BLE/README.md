# Ch16 BLE

## Goal

- BLE basics, IRQ events, advertising, naming, sensor and control patterns

## Typical Pins

- no fixed BLE signal pins
- optional peripherals often use:
- LED `GPIO2`
- ADC `GPIO34`
- RGB `GPIO25`, `GPIO26`, `GPIO27`
- servo `GPIO18`

## Main Modules

- `ubluetooth`
- `machine.Pin`
- `machine.ADC`
- `machine.PWM`
- `time`

## What To Connect

- phone or BLE-capable client
- optional LED, RGB LED, ADC sensor, servo

## Notes

- firmware support can vary
- stronger than before, but still worth hardware-testing before a real lesson
