# Ch10_DAC

## Purpose
Built-in DAC output, ramps, waveforms, ADC-to-DAC, mixed DAC/PWM/serial/display tasks.

## Subfolders
- Ch10_DAC_1_Simple - 10 examples
- Ch10_DAC_2_Average - 10 examples
- Ch10_DAC_3_Advanced - 10 examples

## Typical Pins
Built-in DAC outputs: GPIO25 and GPIO26. Optional ADC input often on GPIO34.

## Libraries
Mostly core only; some mixed lessons use OLED/Serial libraries.

## What To Connect
Oscilloscope or speaker via amplifier/resistor network, optional potentiometer and display.

## ESP32-WROOM Notes
ESP32 DAC is a key differentiator from Arduino Uno and deserves real lab time with a scope.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
