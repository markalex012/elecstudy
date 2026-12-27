from machine import Pin, I2C
from time import sleep

DEVICE_ADDR = 0x20
i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)

while True:
    try:
        data = i2c.readfrom(DEVICE_ADDR, 4)
        print("Received bytes:", list(data))
    except OSError:
        print("Could not read 4 bytes from", hex(DEVICE_ADDR))
    sleep(1)
