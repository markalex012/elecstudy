from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
while True:
    for led in leds:
        led.value(not button.value())
    sleep(0.05)
