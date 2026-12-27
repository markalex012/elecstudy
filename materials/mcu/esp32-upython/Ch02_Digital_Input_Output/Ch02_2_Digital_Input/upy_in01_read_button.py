from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
while True:
    print(button.value())
    sleep(0.2)
