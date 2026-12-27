from machine import Pin, Timer
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
timer = Timer(0)
ms_count = 0

def tick(timer):
    global ms_count
    ms_count += 100

def lap(pin):
    print("Lap =", ms_count)

timer.init(period=100, mode=Timer.PERIODIC, callback=tick)
button.irq(trigger=Pin.IRQ_FALLING, handler=lap)

while True:
    sleep(1)
