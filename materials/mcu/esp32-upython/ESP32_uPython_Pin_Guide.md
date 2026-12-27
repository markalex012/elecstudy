# ESP32 MicroPython Pin Guide

## Safe General-Purpose Pins

- `GPIO2`
- `GPIO4`
- `GPIO5`
- `GPIO18`
- `GPIO19`
- `GPIO21`
- `GPIO22`
- `GPIO23`
- `GPIO25`
- `GPIO26`
- `GPIO27`
- `GPIO32`
- `GPIO33`

## Input-Only Pins

- `GPIO34`
- `GPIO35`
- `GPIO36`
- `GPIO39`

Use these for ADC or digital input only.

## Boot-Strapping / Sensitive Pins

- `GPIO0`
- `GPIO2`
- `GPIO5`
- `GPIO12`
- `GPIO15`

These can affect boot behavior. Use them carefully in teaching circuits.

## ADC Pins

- Common ADC pins: `GPIO32`, `GPIO33`, `GPIO34`, `GPIO35`, `GPIO36`, `GPIO39`
- Input-only ADC-friendly pins: `GPIO34`, `GPIO35`, `GPIO36`, `GPIO39`

## DAC Pins

- `GPIO25`
- `GPIO26`

## I2C Default Teaching Pins

- `SDA = GPIO21`
- `SCL = GPIO22`

## SPI Common Teaching Pins

- `SCK = GPIO18`
- `MISO = GPIO19`
- `MOSI = GPIO23`
- choose `CS` per device, often `GPIO5`

## UART Teaching Pins

- `UART0` is often tied to USB serial
- common extra UART teaching pins:
- `TX = GPIO17`
- `RX = GPIO16`

## Touch Pins

- `GPIO4`
- `GPIO12`
- `GPIO13`
- `GPIO14`
- `GPIO15`
- `GPIO27`
- `GPIO32`
- `GPIO33`

Prefer `GPIO4`, `GPIO27`, `GPIO32`, `GPIO33` for calmer beginner lessons.

## PWM Notes

- ESP32 can do PWM on many output-capable pins
- for stable lessons prefer:
- `GPIO2`, `GPIO4`, `GPIO5`, `GPIO18`, `GPIO19`, `GPIO21`, `GPIO22`, `GPIO23`, `GPIO25`, `GPIO26`, `GPIO27`, `GPIO32`, `GPIO33`

## OneWire Teaching Pin

- common default: `GPIO4`

## Simple Classroom Recommendation

If you want one reusable classroom wiring set, these are a strong base:

- `GPIO2` for built-in LED style demos
- `GPIO4` for OneWire or touch
- `GPIO18`, `GPIO19`, `GPIO23` for SPI
- `GPIO21`, `GPIO22` for I2C
- `GPIO25`, `GPIO26` for DAC
- `GPIO32`, `GPIO33`, `GPIO34` for ADC
- `GPIO16`, `GPIO17` for extra UART
