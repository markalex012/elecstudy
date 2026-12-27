# Ch09_OneWire

## Purpose
DS18B20 basics, averaging, alarms, ROM codes, multi-sensor work and OneWire dashboards.

## Subfolders
- Ch09_OneWire_1_Simple - 10 examples
- Ch09_OneWire_2_Average - 10 examples
- Ch09_OneWire_3_Advanced - 10 examples

## Typical Pins
A common OneWire data choice in the course is D4.

## Libraries
OneWire, DallasTemperature, plus LCD/OLED libraries in some examples.

## What To Connect
DS18B20 sensors with 4.7k pull-up resistor, optional LCD/OLED/RGB/buzzer.

## Arduino Uno Notes
This chapter works well as a sensor-focused continuation after ADC and I2C.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
