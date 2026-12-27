from machine import Pin
from time import sleep
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT), Pin(18, Pin.OUT), Pin(19, Pin.OUT)]
while True:
    for index in [0,1,2,3,4,3,2,1]:
        for led in leds:
            led.off()
        leds[index].on()
        sleep(0.08)
