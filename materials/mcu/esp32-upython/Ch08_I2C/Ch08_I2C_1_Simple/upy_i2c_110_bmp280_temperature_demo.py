from machine import Pin, I2C
from time import sleep

BMP280_ADDR = 0x76
i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)

while True:
    try:
        chip_id = i2c.readfrom_mem(BMP280_ADDR, 0xD0, 1)[0]
        print("BMP280 chip id:", hex(chip_id))
        print("Use this as a starting point for a full driver")
    except OSError:
        print("BMP280 not found at", hex(BMP280_ADDR))
    sleep(2)
