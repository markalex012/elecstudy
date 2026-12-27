from machine import Pin
from time import sleep
b1 = Pin(13, Pin.IN, Pin.PULL_UP)
b2 = Pin(14, Pin.IN, Pin.PULL_UP)
l1 = Pin(2, Pin.OUT)
l2 = Pin(4, Pin.OUT)
while True:
    l1.value(not b1.value())
    l2.value(not b2.value())
    sleep(0.05)
