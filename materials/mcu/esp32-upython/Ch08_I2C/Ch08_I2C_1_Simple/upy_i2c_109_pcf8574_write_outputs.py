from machine import Pin, I2C
from time import sleep

PCF_ADDR = 0x20
i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)
value = 0x01

while True:
    try:
        i2c.writeto(PCF_ADDR, bytes([value]))
        print("PCF8574 output:", bin(value))
    except OSError:
        print("PCF8574 not found at", hex(PCF_ADDR))

    value <<= 1
    if value > 0x80:
        value = 0x01
    sleep(0.5)
