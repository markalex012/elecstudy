from machine import Timer
from time import sleep

timer = Timer(0)
value = 0

def tick(timer):
    global value
    value += 1

timer.init(period=300, mode=Timer.PERIODIC, callback=tick)

while True:
    local_copy = value
    print("Copy =", local_copy)
    sleep(0.4)
