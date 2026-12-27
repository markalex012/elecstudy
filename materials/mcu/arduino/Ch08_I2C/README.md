# Ch08_I2C

## Purpose
Bus scanning, LCD/OLED, RTC, BMP280, EEPROM, PCF8574 and combined I2C dashboards.

## Subfolders
- Ch08_I2C_1_Simple - 10 examples
- Ch08_I2C_2_Average - 10 examples
- Ch08_I2C_3_Advanced - 10 examples

## Typical Pins
Uno I2C pins: A4 SDA and A5 SCL.

## Libraries
Wire, LiquidCrystal_I2C, RTClib, Adafruit_GFX, Adafruit_SSD1306, Adafruit_BMP280.

## What To Connect
I2C LCD, OLED, RTC, BMP280, EEPROM, PCF8574.

## Arduino Uno Notes
Uno I2C wiring is stable and classroom-friendly when modules already include pull-ups.

## Quick Advice
- Keep GND common between Arduino and every external module.
- On Uno, PWM is only on a limited set of pins.
- Be careful with D0 and D1 because they are shared with USB serial.
