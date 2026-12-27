from machine import Pin
from time import sleep
buttons = [Pin(p, Pin.IN, Pin.PULL_UP) for p in (13,14,25,26)]
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
while True:
    for i in range(4):
        leds[i].value(not buttons[i].value())
    sleep(0.05)
