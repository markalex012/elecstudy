from machine import Pin
from time import sleep
red = Pin(2, Pin.OUT)
blue = Pin(4, Pin.OUT)
while True:
    for i in range(3):
        red.on()
        blue.off()
        sleep(0.1)
        red.off()
        sleep(0.1)
    for i in range(3):
        blue.on()
        red.off()
        sleep(0.1)
        blue.off()
        sleep(0.1)
