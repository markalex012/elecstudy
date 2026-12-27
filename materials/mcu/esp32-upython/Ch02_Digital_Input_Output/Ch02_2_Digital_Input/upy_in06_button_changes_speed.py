from machine import Pin
from time import sleep
button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
speed = 0.5
last = 1
while True:
    now = button.value()
    if last == 1 and now == 0:
        speed = 0.2 if speed == 0.5 else 0.5
        sleep(0.2)
    last = now
    led.on()
    sleep(speed)
    led.off()
    sleep(speed)
