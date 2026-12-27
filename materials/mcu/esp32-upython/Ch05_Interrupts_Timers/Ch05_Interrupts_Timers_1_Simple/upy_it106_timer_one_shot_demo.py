from machine import Timer
from time import sleep

timer = Timer(0)

def once(timer):
    print("One shot fired")

timer.init(period=2000, mode=Timer.ONE_SHOT, callback=once)

while True:
    sleep(1)
