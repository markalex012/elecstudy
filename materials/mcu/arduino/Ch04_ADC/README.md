# Ch04_ADC

## Purpose
analogRead basics, averaging, filtering, threshold tasks, ADC-controlled output and interactive analog projects.

## Subfolders
- Ch04_ADC_1_Simple - 10 examples
- Ch04_ADC_2_Average - 10 examples
- Ch04_ADC_3_Advanced - 10 examples
- Ch04_ADC_4_ADC_IO - 10 examples

## Typical Pins
Main analog inputs: A0-A5. Some examples also mix analog input with digital outputs on D pins.

## Libraries
Servo, LiquidCrystal, SevSeg in selected examples.

## What To Connect
Potentiometers, analog sensors, LEDs, buzzer, servo, LCD, 4-digit 7-segment.

## Arduino Uno Notes
Uno ADC range is 0..1023, which is a key difference from ESP32 lessons.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
