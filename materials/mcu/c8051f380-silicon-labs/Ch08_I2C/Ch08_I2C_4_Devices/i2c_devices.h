#ifndef I2C_DEVICES_H
#define I2C_DEVICES_H

#include "compiler_defs.h"
#include "C8051F380_defs.h"
#include "i2c_soft.h"

#define I2C_ADDR_DS3231   0x68
#define I2C_ADDR_PCF8574  0x20
#define I2C_ADDR_AT24C02  0x50
#define I2C_ADDR_LM75     0x48
#define I2C_ADDR_TMP102   0x48
#define I2C_ADDR_BH1750   0x23
#define I2C_ADDR_SSD1306  0x3C
#define I2C_ADDR_PCF8591  0x48
#define I2C_ADDR_MCP4725  0x60
#define I2C_ADDR_ADS1115  0x48
#define I2C_ADDR_INA219   0x40
#define I2C_ADDR_MPU6050  0x68
#define I2C_ADDR_BME280   0x76
#define I2C_ADDR_BMP280   0x76
#define I2C_ADDR_AHT10    0x38
#define I2C_ADDR_MLX90614 0x5A
#define I2C_ADDR_PCA9685  0x40
#define I2C_ADDR_MCP23017 0x20

void ssd1306_send_command(U8 cmd);
void ssd1306_send_data(U8 data);
void ssd1306_basic_init(void);
void bh1750_start_continuous(void);
bit  at24c02_write_byte(U8 memAddr, U8 value);
bit  at24c02_read_byte(U8 memAddr, U8 *value);
bit  pcf8574_write(U8 value);
bit  pcf8574_read(U8 *value);

#endif
