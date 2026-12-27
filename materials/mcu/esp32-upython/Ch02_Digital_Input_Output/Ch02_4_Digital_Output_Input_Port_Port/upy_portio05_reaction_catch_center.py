from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18,19)]
path = [0,1,2,3,4,3,2,1]
while True:
    for index in path:
        for led in leds: led.off()
        leds[index].on()
        if index == 2 and button.value() == 0:
            print("Great catch")
            sleep(0.5)
        sleep(0.08)
