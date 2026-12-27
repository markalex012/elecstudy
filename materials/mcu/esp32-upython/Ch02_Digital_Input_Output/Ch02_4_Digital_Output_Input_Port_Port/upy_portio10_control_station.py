from machine import Pin
from time import sleep
buttons = [Pin(p, Pin.IN, Pin.PULL_UP) for p in (13,14,25)]
led = Pin(2, Pin.OUT)
mode = 0
while True:
    if buttons[0].value() == 0: mode = 0
    if buttons[1].value() == 0: mode = 1
    if buttons[2].value() == 0: mode = 2
    if mode == 0:
        led.on()
    elif mode == 1:
        led.off()
    else:
        led.value(not led.value())
        sleep(0.1)
    sleep(0.05)
