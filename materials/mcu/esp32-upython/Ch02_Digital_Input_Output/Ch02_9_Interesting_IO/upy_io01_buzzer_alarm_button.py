from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
buzzer = Pin(27, Pin.OUT)
while True:
    buzzer.value(not button.value())
    sleep(0.05)
