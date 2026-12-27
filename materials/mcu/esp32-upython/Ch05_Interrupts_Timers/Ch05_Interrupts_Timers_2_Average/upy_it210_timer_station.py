from machine import Pin, Timer
from time import sleep

leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT)]
timer = Timer(0)
state = 0

def tick(timer):
    global state
    state = 1 - state
    leds[0].value(state)
    leds[1].value(1 - state)

timer.init(period=400, mode=Timer.PERIODIC, callback=tick)

while True:
    sleep(1)
