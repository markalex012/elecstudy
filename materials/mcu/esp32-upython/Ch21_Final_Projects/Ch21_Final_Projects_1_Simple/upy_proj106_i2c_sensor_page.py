from machine import I2C, Pin
from time import sleep

i2c = I2C(0, scl=Pin(22), sda=Pin(21))

while True:
    print("I2C project devices:", i2c.scan())
    sleep(2)
