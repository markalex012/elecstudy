# Ch02 Digital Input Output

## Goal

- digital output, digital input, grouped LEDs, `7-segment`, LCD, and small digital projects

## Typical Pins

- output-friendly: `GPIO2`, `GPIO4`, `GPIO5`, `GPIO18`, `GPIO19`, `GPIO21`, `GPIO22`, `GPIO23`, `GPIO25`, `GPIO26`, `GPIO27`, `GPIO32`, `GPIO33`
- input-only for reading only: `GPIO34`, `GPIO35`, `GPIO36`, `GPIO39`

## Main Modules

- `machine.Pin`
- `time`

## What To Connect

- LEDs and resistors
- buttons
- `7-segment` display `CC/CA`
- `LCD 2x16`
- buzzer, relay, PIR, tilt sensor, `L298N` depending on the subfolder

## Notes

- avoid using boot-sensitive pins as the first choice for classroom LED/button labs
- this is the widest basic hardware chapter in the course
