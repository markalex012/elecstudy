from machine import Pin
from time import sleep
door = Pin(13, Pin.IN, Pin.PULL_UP)
while True:
    print("OPEN" if door.value() == 0 else "CLOSED")
    sleep(0.2)
