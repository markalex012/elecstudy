from machine import Timer
from time import sleep

timer = Timer(0)
count = 0

def tick(timer):
    global count
    count += 1

timer.init(period=1000, mode=Timer.PERIODIC, callback=tick)

while True:
    print("Timer count =", count)
    sleep(1)
