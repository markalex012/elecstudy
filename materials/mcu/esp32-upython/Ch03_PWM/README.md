# Ch03 PWM

## Goal

- brightness control, RGB mixing, buzzer tones, DC motor speed, servo basics

## Typical Pins

- PWM-friendly classroom pins: `GPIO2`, `GPIO4`, `GPIO5`, `GPIO18`, `GPIO19`, `GPIO21`, `GPIO22`, `GPIO23`, `GPIO25`, `GPIO26`, `GPIO27`, `GPIO32`, `GPIO33`
- servo examples often use `GPIO18`

## Main Modules

- `machine.PWM`
- `machine.Pin`
- `time`

## What To Connect

- LED and RGB LED
- buzzer
- DC motor driver such as `L298N`
- servo motor

## Notes

- keep motor and servo power separate from the board when needed
- check ground sharing before class demos
