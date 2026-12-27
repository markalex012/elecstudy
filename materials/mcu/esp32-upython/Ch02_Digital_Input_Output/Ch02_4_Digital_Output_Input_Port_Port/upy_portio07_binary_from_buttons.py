from machine import Pin
from time import sleep
buttons = [Pin(p, Pin.IN, Pin.PULL_UP) for p in (13,14,25,26)]
while True:
    value = 0
    for i, b in enumerate(buttons):
        value |= ((0 if b.value() else 1) << i)
    print("Value =", value)
    sleep(0.2)
