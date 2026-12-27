from machine import Pin
from time import sleep
left = Pin(13, Pin.IN, Pin.PULL_UP)
right = Pin(14, Pin.IN, Pin.PULL_UP)
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
index = 0
while True:
    if left.value() == 0:
        index = (index - 1) % 4
        sleep(0.2)
    if right.value() == 0:
        index = (index + 1) % 4
        sleep(0.2)
    for i, led in enumerate(leds):
        led.value(i == index)
