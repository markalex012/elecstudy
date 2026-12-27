from machine import Pin
from time import sleep
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT)]
while True:
    for value in range(8):
        for bit in range(3):
            leds[bit].value((value >> bit) & 1)
        sleep(0.5)
