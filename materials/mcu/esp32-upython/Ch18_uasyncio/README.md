# Ch18 uasyncio

## Goal

- cooperative multitasking, multiple coroutines, polling, async monitors and small async systems

## Typical Pins

- LED `GPIO2`
- button `GPIO18`
- ADC `GPIO34`
- optional PWM or other peripherals depending on the lesson

## Main Modules

- `uasyncio`
- `machine.Pin`
- `machine.ADC`
- `time`

## What To Connect

- LED
- button
- optional sensors and outputs for async demos

## Notes

- this is the correct MicroPython teaching path instead of FreeRTOS-style lessons
- one of the most important bridge chapters before final projects
