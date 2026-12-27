from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
pairs = [(0,7),(1,6),(2,5),(3,4)]
while True:
    for a,b in pairs:
        leds[a].on()
        leds[b].on()
        sleep(0.2)
    for led in leds:
        led.off()
