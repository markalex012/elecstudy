from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
pattern = [0,1,3,7,15,31,63,127,255,127,63,31,15,7,3,1]
while True:
    for value in pattern:
        for bit in range(8):
            leds[bit].value((value >> bit) & 1)
        sleep(0.1)
