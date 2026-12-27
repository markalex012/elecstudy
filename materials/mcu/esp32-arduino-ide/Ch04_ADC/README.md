# Ch04_ADC

## Purpose
analogRead basics, filtering, averaging, thresholds, ADC-driven LEDs, RGB, buzzer, motor, servo and 7-segment password tasks.

## Subfolders
- Ch04_ADC_1_Simple - 10 examples
- Ch04_ADC_2_Average - 10 examples
- Ch04_ADC_3_Advanced - 10 examples
- Ch04_ADC_4_ADC_IO - 10 examples

## Typical Pins
Preferred ADC inputs: GPIO32, 33, 34, 35. GPIO34/35 are input-only and are good for sensors/potentiometers.

## Libraries
ESP32Servo, LiquidCrystal, SevSeg in selected display examples.

## What To Connect
Potentiometers, analog sensors, LEDs, RGB, buzzer, servo, motor, LCD, 4-digit 7-segment.

## ESP32-WROOM Notes
ESP32 ADC range is usually 0..4095. Many examples also set ADC_11db attenuation.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
