from machine import Pin
from time import sleep
buttons = [Pin(p, Pin.IN, Pin.PULL_UP) for p in (13,14,25,26,27)]
while True:
    if buttons[0].value() == 0: print("forward")
    if buttons[1].value() == 0: print("backward")
    if buttons[2].value() == 0: print("stop")
    if buttons[3].value() == 0: print("left")
    if buttons[4].value() == 0: print("right")
    sleep(0.1)
