from machine import Pin
from time import sleep
import urandom
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    value = urandom.getrandbits(8)
    for bit in range(8):
        leds[bit].value((value >> bit) & 1)
    sleep(0.15)
