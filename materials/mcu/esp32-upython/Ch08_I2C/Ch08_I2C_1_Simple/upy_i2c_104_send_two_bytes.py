from machine import Pin, I2C
from time import sleep

DEVICE_ADDR = 0x20
i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)
first = 1
second = 100

while True:
    packet = bytes([first, second])
    try:
        i2c.writeto(DEVICE_ADDR, packet)
        print("Sent:", list(packet))
    except OSError:
        print("I2C write error at", hex(DEVICE_ADDR))

    first = (first + 1) % 256
    second = (second + 5) % 256
    sleep(1)
