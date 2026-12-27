from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
while True:
    led.value(not button.value())
    sleep(0.05)
