from machine import Pin
from time import sleep
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT)]
while True:
    for led in leds:
        for item in leds:
            item.off()
        led.on()
        sleep(0.2)
