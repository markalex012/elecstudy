# Ch05_Interrupts

## Purpose
External interrupts, counters, shared variable safety and interrupt-driven control examples.

## Subfolders
- Ch05_Interrupts_1_Simple - 10 examples
- Ch05_Interrupts_2_Average - 10 examples
- Ch05_Interrupts_3_Advanced - 10 examples

## Typical Pins
External interrupts on Uno are easiest on D2 and D3.

## Libraries
Servo in mixed lessons.

## What To Connect
Buttons, LEDs, optional servo, motor and displays.

## Arduino Uno Notes
This chapter is a good place to highlight `attachInterrupt()` and the special role of D2/D3 on Uno.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
