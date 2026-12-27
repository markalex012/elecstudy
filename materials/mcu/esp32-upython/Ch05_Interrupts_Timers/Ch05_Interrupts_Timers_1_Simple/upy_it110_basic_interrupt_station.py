from machine import Pin, Timer
from time import sleep

led = Pin(2, Pin.OUT)
button = Pin(13, Pin.IN, Pin.PULL_UP)
timer = Timer(0)
enabled = True

def blink(timer):
    if enabled:
        led.value(not led.value())

def toggle(pin):
    global enabled
    enabled = not enabled

button.irq(trigger=Pin.IRQ_FALLING, handler=toggle)
timer.init(period=300, mode=Timer.PERIODIC, callback=blink)

while True:
    sleep(1)
