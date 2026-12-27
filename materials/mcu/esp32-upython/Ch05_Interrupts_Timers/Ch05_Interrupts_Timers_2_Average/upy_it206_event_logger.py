from machine import Pin
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)

def pressed(pin):
    print("IRQ event")

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
