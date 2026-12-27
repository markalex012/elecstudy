# Ch08 I2C 4 Devices

## Goal

- a richer device library for the C8051F380 I2C chapter
- one file per device or per small device scenario
- mixed examples with `LCD 2x16`, RTC, OLED, EEPROM and sensors

## Devices Covered

- DS3231
- PCF8574
- AT24C02
- LM75
- TMP102
- BH1750
- SSD1306
- PCF8591
- MCP4725
- ADS1115
- INA219
- MPU6050
- BME280
- BMP280
- AHT10
- MLX90614
- PCA9685
- MCP23017

## Extra Support

- `start.uvproj`, `start.uvopt`, `start.uvgui.marka`
- `LCD_Func4bit.c`
- `LCD_Func4bit.h`

## Notes

- these examples keep the same Keil uVision style used across the C8051F380 course
- initialization stays inside `main()`
- software I2C is used on `P1.0` and `P1.1`
