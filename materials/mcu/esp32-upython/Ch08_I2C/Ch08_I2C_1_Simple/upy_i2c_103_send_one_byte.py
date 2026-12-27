from machine import Pin, I2C
from time import sleep

DEVICE_ADDR = 0x20
i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)
value = 0

while True:
    try:
        i2c.writeto(DEVICE_ADDR, bytes([value]))
        print("Sent", value, "to device", hex(DEVICE_ADDR))
    except OSError:
        print("Device", hex(DEVICE_ADDR), "not responding")

    value = (value + 1) % 256
    sleep(1)
