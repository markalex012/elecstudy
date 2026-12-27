# Ch08 I2C

## Goal

- I2C scanning, device reads and writes, LCD/OLED/RTC/expanders/sensors

## Typical Pins

- `SDA = GPIO21`
- `SCL = GPIO22`

## Main Modules

- `machine.I2C`
- `time`
- optional chapter-specific modules such as `ntptime` or display drivers

## What To Connect

- `LCD I2C`
- `SSD1306 OLED`
- RTC
- `PCF8574`
- EEPROM
- `BMP280`

## Notes

- this is one of the best chapters for multi-device labs on one bus
- scan the bus before every lesson if hardware changes often
