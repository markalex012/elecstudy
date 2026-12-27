# Ch11_Touch_Pins

## Purpose
Capacitive touch input, touch-driven LEDs/RGB/servo/games and combined touch projects.

## Subfolders
- Ch11_Touch_Pins_1_Simple - 10 examples
- Ch11_Touch_Pins_2_Average - 10 examples
- Ch11_Touch_Pins_3_Advanced - 10 examples

## Typical Pins
Touch pads used in course: T0(GPIO4), T3(GPIO15), T4(GPIO13), T5(GPIO12).

## Libraries
ESP32 touchRead plus optional ESP32Servo, OLED, DAC and Serial tools.

## What To Connect
Touch wires/pads, LEDs, servo, optional OLED.

## ESP32-WROOM Notes
GPIO12 and GPIO15 are strapping-related. For safer classroom builds prefer T0(GPIO4), GPIO13, GPIO14, GPIO27, GPIO32, GPIO33 when possible.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
