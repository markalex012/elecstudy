# Ch11 Touch Pins

## Goal

- capacitive touch reading, threshold detection, touch-based control and games

## Typical Pins

- preferred: `GPIO4`, `GPIO27`, `GPIO32`, `GPIO33`
- also available but more sensitive: `GPIO12`, `GPIO13`, `GPIO14`, `GPIO15`

## Main Modules

- `machine.TouchPad`
- `machine.Pin`
- `machine.PWM`
- `time`

## What To Connect

- touch pads or simple conductive foil surfaces
- optionally LEDs, buzzer, RGB LED, servo

## Notes

- watch `GPIO12` and `GPIO15` because they can be boot-sensitive
- this chapter is great for playful projects and HMI ideas
