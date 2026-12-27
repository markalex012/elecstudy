from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    for value in range(256):
        for bit in range(8):
            leds[bit].value((value >> bit) & 1)
        sleep(0.05)
