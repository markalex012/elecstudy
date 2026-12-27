# Ch05 Interrupts Timers

## Goal

- button interrupts, pin IRQ, timer-style behavior, event-driven logic

## Typical Pins

- buttons: `GPIO18`, `GPIO19`, `GPIO21`, `GPIO22`, `GPIO23`
- LED: `GPIO2`

## Main Modules

- `machine.Pin`
- `machine.Timer`
- `time`

## What To Connect

- buttons
- LEDs
- optionally buzzer, relay, PWM load, servo

## Notes

- in MicroPython, `Timer` is a natural companion to interrupt lessons
- keep ISR logic short and simple in real classroom examples
