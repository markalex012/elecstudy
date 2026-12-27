from machine import Pin
from time import sleep

led = Pin(2, Pin.OUT)
button = Pin(13, Pin.IN, Pin.PULL_UP)

def pressed(pin):
    led.value(not led.value())

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
