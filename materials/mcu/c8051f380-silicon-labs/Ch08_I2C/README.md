# Ch08 I2C

## Goal

- SMBus/I2C communication with many real external devices
- RTC, EEPROM, I/O expanders, ADC/DAC, OLED, motion, light, pressure, temperature, humidity, current and PWM driver devices

## Subchapters

- `Ch08_I2C_1_Simple`
- `Ch08_I2C_2_Average`
- `Ch08_I2C_3_Advanced`
- `Ch08_I2C_4_Devices`

## Typical Pins

- software I2C examples in the new device folder use `P1.0=SCL` and `P1.1=SDA`
- status LED examples usually use `P0.5`

## Libraries / Headers

- `compiler_defs.h`
- `C8051F380_defs.h`
- local `functions.*`
- local `i2c_soft.*`
- local `i2c_devices.*`
- optional `ds1307.*`

## What To Connect

- DS1307 or DS3231 RTC
- PCF8574 or MCP23017 expander
- AT24C02 EEPROM
- LM75 or TMP102 temperature sensor
- BH1750 light sensor
- SSD1306 OLED
- PCF8591 ADC/DAC
- MCP4725 DAC
- ADS1115 ADC
- INA219 current sensor
- MPU6050 motion sensor
- BME280 or BMP280
- AHT10 humidity sensor
- MLX90614 IR temperature sensor
- PCA9685 PWM / servo driver
