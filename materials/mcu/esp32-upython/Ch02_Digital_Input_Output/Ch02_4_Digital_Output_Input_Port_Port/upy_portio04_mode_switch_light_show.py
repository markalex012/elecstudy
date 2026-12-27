from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
mode = 0
last = 1
while True:
    now = button.value()
    if last == 1 and now == 0:
        mode = (mode + 1) % 3
        sleep(0.2)
    last = now
    if mode == 0:
        for led in leds: led.on()
    elif mode == 1:
        for i, led in enumerate(leds): led.value(i % 2 == 0)
    else:
        for i, led in enumerate(leds): led.value(i % 2 == 1)
    sleep(0.1)
