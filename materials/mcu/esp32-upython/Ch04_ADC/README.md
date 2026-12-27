# Ch04 ADC

## Goal

- analog reading, filtering, thresholds, averaging, sensor-to-output control

## Typical Pins

- recommended ADC pins: `GPIO32`, `GPIO33`, `GPIO34`, `GPIO35`, `GPIO36`, `GPIO39`

## Main Modules

- `machine.ADC`
- `machine.Pin`
- `machine.PWM`
- `time`

## What To Connect

- potentiometers
- analog sensors
- optionally LED, buzzer, motor, servo

## Notes

- `GPIO34` to `GPIO39` are input-only and great for ADC lessons
- use `ADC.ATTN_11DB` in many lessons for a wider input range
