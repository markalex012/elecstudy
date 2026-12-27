from machine import Pin
from time import sleep
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19,21,22,23)]
while True:
    for led in leds: led.on()
    sleep(0.5)
    for led in leds: led.off()
    sleep(0.5)
