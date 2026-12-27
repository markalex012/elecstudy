from machine import Pin
from time import sleep
b1 = Pin(13, Pin.IN, Pin.PULL_UP)
b2 = Pin(14, Pin.IN, Pin.PULL_UP)
b3 = Pin(25, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
speed = 0.5
while True:
    if b1.value() == 0: speed = 0.8
    if b2.value() == 0: speed = 0.4
    if b3.value() == 0: speed = 0.1
    led.on(); sleep(speed)
    led.off(); sleep(speed)
