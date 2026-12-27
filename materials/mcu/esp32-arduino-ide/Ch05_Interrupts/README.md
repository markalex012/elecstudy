# Ch05_Interrupts

## Purpose
External interrupts, shared variables, emergency stop, counters, PWM/servo/motor control from interrupt events.

## Subfolders
- Ch05_Interrupts_1_Simple - 10 examples
- Ch05_Interrupts_2_Average - 10 examples
- Ch05_Interrupts_3_Advanced - 10 examples

## Typical Pins
Interrupt-capable buttons usually on GPIO13, 14, 27. Output indicators on GPIO2, 4, 5.

## Libraries
ESP32Servo in mixed servo tasks.

## What To Connect
Buttons, LEDs, optional servo/motor/RGB.

## ESP32-WROOM Notes
Use volatile for shared ISR variables and keep ISR bodies small.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
