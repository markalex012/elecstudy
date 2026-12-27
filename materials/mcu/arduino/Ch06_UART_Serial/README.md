# Ch06_UART

## Purpose
This folder acts as a container for the first simple UART serial set.

## Subfolders
- Ch06_UART_Serial - 10 examples

## Typical Pins
UART on Uno uses D0 RX and D1 TX, which are shared with USB Serial.

## Libraries
Serial and core tools.

## What To Connect
Arduino Uno and USB Serial connection.

## Arduino Uno Notes
This chapter is structurally uneven: it contains `Ch06_UART_Serial/Ch06_UART_Serial_1_Simple`, while later UART levels also exist as a separate top-level chapter.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
