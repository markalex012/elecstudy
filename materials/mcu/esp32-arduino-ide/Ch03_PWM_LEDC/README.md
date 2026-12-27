# Ch03_PWM_LEDC

## Purpose
LEDC PWM, RGB, DC motor, servo and interactive PWM scenarios.

## Subfolders
- Ch03_PWM_LEDC_1_Simple - 10 examples
- Ch03_PWM_LEDC_2_Average - 10 examples
- Ch03_PWM_LEDC_3_Advanced - 10 examples
- Ch03_PWM_LEDC_4_PWM_IO - 10 examples
- Ch03_PWM_LEDC_5_PWM_IO_Extended - 10 examples

## Typical Pins
Typical PWM pins: GPIO2, 4, 5, 18, 19, 23. Servo often on GPIO13. Buttons often on GPIO13, 14, 25, 26, 27.

## Libraries
ESP32Servo for servo examples. Core LEDC API for PWM.

## What To Connect
LEDs/RGB LED, L298N + DC motor, servo motor, optional buttons and Serial Monitor.

## ESP32-WROOM Notes
On ESP32 use LEDC instead of AVR-style analogWrite as the teaching baseline.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
