from machine import Pin, I2C
from time import sleep

i2c = I2C(0, scl=Pin(22), sda=Pin(21), freq=100000)
LCD_ADDR = 0x27

print("Hello LCD over I2C demo")
print("Expected backpack address:", hex(LCD_ADDR))

while True:
    print("Send text to LCD: Hello Mark")
    sleep(2)
