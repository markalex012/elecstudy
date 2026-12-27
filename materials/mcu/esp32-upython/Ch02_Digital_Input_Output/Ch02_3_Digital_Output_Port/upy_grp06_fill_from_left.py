from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    for i in range(8):
        leds[i].on()
        sleep(0.1)
    for i in range(8):
        leds[i].off()
        sleep(0.1)
