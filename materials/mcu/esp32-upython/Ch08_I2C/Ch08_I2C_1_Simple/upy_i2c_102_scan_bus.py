from machine import Pin, I2C
from time import sleep

i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)

while True:
    devices = i2c.scan()
    if devices:
        print("Found I2C devices:")
        for address in devices:
            print("0x{:02X}".format(address))
    else:
        print("No I2C devices found")
    sleep(3)
