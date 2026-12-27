from machine import Pin, Timer
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
enabled = True
timer = Timer(0)

def blink(timer):
    if enabled:
        led.value(not led.value())

def pressed(pin):
    global enabled
    enabled = not enabled

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)
timer.init(period=200, mode=Timer.PERIODIC, callback=blink)

while True:
    sleep(1)
