from machine import Pin
from time import sleep

b1 = Pin(13, Pin.IN, Pin.PULL_UP)
b2 = Pin(14, Pin.IN, Pin.PULL_UP)
l1 = Pin(2, Pin.OUT)
l2 = Pin(4, Pin.OUT)

def p1(pin):
    l1.value(not l1.value())

def p2(pin):
    l2.value(not l2.value())

b1.irq(trigger=Pin.IRQ_FALLING, handler=p1)
b2.irq(trigger=Pin.IRQ_FALLING, handler=p2)

while True:
    sleep(1)
