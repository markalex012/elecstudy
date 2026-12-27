from machine import Pin, I2C
from time import sleep

i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)

print("ESP32 MicroPython I2C master started")
print("SCL = GPIO22, SDA = GPIO21")

while True:
    print("I2C is ready")
    sleep(2)
