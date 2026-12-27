from machine import Pin
from time import sleep
import urandom
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT), Pin(18, Pin.OUT)]
while True:
    value = urandom.getrandbits(4)
    for bit in range(4):
        leds[bit].value((value >> bit) & 1)
    sleep(0.2)
