from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
state = 0
last = 1
while True:
    now = button.value()
    if last == 1 and now == 0:
        state = 0 if state else 1
        led.value(state)
        sleep(0.2)
    last = now
