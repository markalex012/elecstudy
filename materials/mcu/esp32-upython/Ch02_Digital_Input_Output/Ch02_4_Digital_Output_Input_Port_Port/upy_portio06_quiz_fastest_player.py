from machine import Pin
from time import sleep
p1 = Pin(13, Pin.IN, Pin.PULL_UP)
p2 = Pin(14, Pin.IN, Pin.PULL_UP)
led1 = Pin(2, Pin.OUT)
led2 = Pin(4, Pin.OUT)
while True:
    if p1.value() == 0:
        led1.on(); led2.off()
        print("Player 1")
        sleep(0.4)
    if p2.value() == 0:
        led2.on(); led1.off()
        print("Player 2")
        sleep(0.4)
