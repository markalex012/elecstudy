# Arduino Uno Pin Guide

## Main Digital Pins
- `D0` to `D13`

## Safe General Digital Output Pins
- `D2`
- `D3`
- `D4`
- `D5`
- `D6`
- `D7`
- `D8`
- `D9`
- `D10`
- `D11`
- `D12`
- `D13`

## Built-In LED
- `D13`

## PWM Pins
- `D3`
- `D5`
- `D6`
- `D9`
- `D10`
- `D11`

Use these for:
- LED dimming
- RGB LED
- motor speed control
- some buzzer or tone-style modulation

## External Interrupt Pins
- `D2`
- `D3`

These are the easiest pins for `attachInterrupt()` lessons on Arduino Uno.

## Hardware UART Pins
- `D0 = RX`
- `D1 = TX`

Important:
- These pins are shared with USB Serial.
- Avoid heavy external wiring on `D0` and `D1` when uploading code.

## SPI Pins
- `D10 = SS`
- `D11 = MOSI`
- `D12 = MISO`
- `D13 = SCK`

## I2C Pins
- `A4 = SDA`
- `A5 = SCL`

## Analog Input Pins
- `A0`
- `A1`
- `A2`
- `A3`
- `A4`
- `A5`

## Common Course Defaults

### LEDs
- `D8`
- `D9`
- `D10`
- `D11`
- `D12`
- `D13`

### Buttons
- `D2`
- `D3`
- `D4`
- `D5`
- `D6`
- `D7`

### Servo
- `D9`

### DC Motor Through L298N
- PWM often on `D9` or `D10`
- direction pins often on `D7` and `D8`

### Potentiometers And Analog Sensors
- `A0`
- `A1`
- `A2`
- `A3`

## Practical Notes
- Uno logic level is `5V`.
- Many modern modules are `3.3V` devices, so check compatibility before wiring.
- `A4` and `A5` can be used as analog inputs or I2C pins, but not both at the same time in the same simple lesson.
- If Serial Monitor behaves strangely, first check whether something external is connected to `D0` and `D1`.
