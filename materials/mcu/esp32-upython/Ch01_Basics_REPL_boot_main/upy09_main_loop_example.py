from machine import Pin
from time import sleep

print("This file is like a simple main.py example")
led = Pin(2, Pin.OUT)

while True:
    led.value(not led.value())
    print("Main loop is running")
    sleep(1)
