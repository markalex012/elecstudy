from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    for i, led in enumerate(leds):
        led.value(i % 2 == 0)
    sleep(0.3)
    for i, led in enumerate(leds):
        led.value(i % 2 == 1)
    sleep(0.3)
