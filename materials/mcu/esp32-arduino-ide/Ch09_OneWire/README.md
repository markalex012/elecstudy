# Ch09_OneWire

## Purpose
DS18B20 basics, averaging, alarms, ROM codes, scratchpad, multi-sensor work and dashboards.

## Subfolders
- Ch09_OneWire_1_Simple - 10 examples
- Ch09_OneWire_2_Average - 10 examples
- Ch09_OneWire_3_Advanced - 10 examples

## Typical Pins
Common OneWire data pin in lessons: GPIO4.

## Libraries
OneWire, DallasTemperature, plus LCD/OLED libraries in display examples.

## What To Connect
DS18B20 sensors, pull-up resistor, optional LCD/OLED/RGB/buzzer.

## ESP32-WROOM Notes
Use a 4.7k pull-up on the OneWire data line.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
