from machine import Pin, I2C
from time import sleep

i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)
RTC_ADDR = 0x68

while True:
    try:
        raw = i2c.readfrom_mem(RTC_ADDR, 0x00, 7)
        print("RTC raw bytes:", list(raw))
    except OSError:
        print("RTC device not found at", hex(RTC_ADDR))
    sleep(2)
