from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
patterns = [1, 3, 7, 15]
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
item = 0
last = 1
while True:
    now = button.value()
    if last == 1 and now == 0:
        item = (item + 1) % len(patterns)
        sleep(0.2)
    last = now
    value = patterns[item]
    for bit in range(4):
        leds[bit].value((value >> bit) & 1)
