from machine import Pin, Timer
from time import sleep

led = Pin(2, Pin.OUT)
timer = Timer(0)
state = 0

def alarm(timer):
    global state
    state = (state + 1) % 3
    print("Level", state)
    led.value(state != 0)

timer.init(period=1500, mode=Timer.PERIODIC, callback=alarm)

while True:
    sleep(1)
