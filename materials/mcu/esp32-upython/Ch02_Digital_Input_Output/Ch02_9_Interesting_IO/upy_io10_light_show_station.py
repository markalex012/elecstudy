from machine import Pin
from time import sleep
import urandom
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
while True:
    mode = urandom.getrandbits(2)
    print("Mode =", mode)
    for i, led in enumerate(leds):
        led.value((mode >> (i % 2)) & 1)
    sleep(0.3)
