from machine import Pin
from time import sleep
red = Pin(2, Pin.OUT)
yellow = Pin(4, Pin.OUT)
green = Pin(5, Pin.OUT)
while True:
    red.on(); yellow.off(); green.off(); sleep(2)
    red.on(); yellow.on(); green.off(); sleep(0.7)
    red.off(); yellow.off(); green.on(); sleep(2)
    red.off(); yellow.on(); green.off(); sleep(0.7)
