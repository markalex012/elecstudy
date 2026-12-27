from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
count = 0
last = 1
while True:
    now = button.value()
    if last == 1 and now == 0:
        count += 1
        print("Count =", count)
        sleep(0.2)
    last = now
