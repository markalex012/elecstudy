# Ch03_PWM

## Purpose
LED dimming, RGB, DC motor speed, servo control and interactive PWM projects.

## Subfolders
- Ch03_PWM_1_Simple - 10 examples
- Ch03_PWM_2_Average - 10 examples
- Ch03_PWM_3_Advanced - 10 examples
- Ch03_PWM_4_PWM_IO - 10 examples
- Ch03_PWM_5_PWM_IO_Extended - 10 examples

## Typical Pins
Main PWM pins on Uno: D3, D5, D6, D9, D10, D11. Servo often on D9 or D10.

## Libraries
Servo library for servo lessons.

## What To Connect
LEDs, RGB LED, potentiometer, servo motor, L298N with DC motor, buttons, Serial Monitor.

## Arduino Uno Notes
Uno uses hardware PWM on a limited set of pins, unlike ESP32 which can map PWM more freely.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
