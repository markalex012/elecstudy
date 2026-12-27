from machine import Pin, Timer
from time import sleep

led = Pin(2, Pin.OUT)
timer = Timer(0)

def blink(timer):
    led.value(not led.value())

timer.init(period=500, mode=Timer.PERIODIC, callback=blink)

while True:
    sleep(1)
