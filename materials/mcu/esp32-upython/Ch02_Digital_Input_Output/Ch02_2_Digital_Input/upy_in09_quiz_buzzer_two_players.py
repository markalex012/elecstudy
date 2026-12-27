from machine import Pin
from time import sleep
b1 = Pin(13, Pin.IN, Pin.PULL_UP)
b2 = Pin(14, Pin.IN, Pin.PULL_UP)
while True:
    if b1.value() == 0:
        print("Player 1")
        sleep(0.4)
    if b2.value() == 0:
        print("Player 2")
        sleep(0.4)
