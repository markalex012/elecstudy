# Ch08_I2C

## Purpose
Wire bus, scanners, LCD/OLED/RTC/BMP280/PCF8574/EEPROM dashboards and combined systems.

## Subfolders
- Ch08_I2C_1_Simple - 10 examples
- Ch08_I2C_2_Average - 10 examples
- Ch08_I2C_3_Advanced - 10 examples

## Typical Pins
Standard ESP32 I2C mapping in the course: SDA=21, SCL=22.

## Libraries
Wire, LiquidCrystal_I2C, Adafruit_GFX, Adafruit_SSD1306, RTClib, Adafruit_BMP280.

## What To Connect
I2C LCD, SSD1306 OLED, DS1307/RTC, BMP280, PCF8574, EEPROM.

## ESP32-WROOM Notes
I2C is one of the cleanest chapters for classroom labs on ESP32-WROOM because GPIO21/22 are stable defaults.

## Quick Advice
- Keep GND common between ESP32 and external modules.
- Use a separate power source for motors/servos/audio amplifiers when needed.
- Avoid forcing boot strapping pins to the wrong level during reset.
