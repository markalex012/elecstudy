from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    for index in list(range(8)) + list(range(6,0,-1)):
        for led in leds: led.off()
        leds[index].on()
        sleep(0.08)
