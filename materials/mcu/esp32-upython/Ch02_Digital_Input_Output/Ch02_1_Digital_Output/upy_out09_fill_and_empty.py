from machine import Pin
from time import sleep
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT), Pin(18, Pin.OUT)]
while True:
    for i in range(len(leds)):
        leds[i].on()
        sleep(0.2)
    for i in range(len(leds)-1, -1, -1):
        leds[i].off()
        sleep(0.2)
