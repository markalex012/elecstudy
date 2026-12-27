from machine import Pin
from time import sleep

button = Pin(18, Pin.IN, Pin.PULL_UP)

while True:
    if button.value() == 0:
        print("Send ESP-NOW trigger packet")
    sleep(0.1)
