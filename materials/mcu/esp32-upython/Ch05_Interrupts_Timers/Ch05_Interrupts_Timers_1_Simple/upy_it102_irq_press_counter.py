from machine import Pin
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
count = 0

def pressed(pin):
    global count
    count += 1

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    print("Count =", count)
    sleep(1)
