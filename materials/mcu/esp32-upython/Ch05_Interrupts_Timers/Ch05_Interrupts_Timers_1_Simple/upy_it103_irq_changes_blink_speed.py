from machine import Pin
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
led = Pin(2, Pin.OUT)
speed = 0.5

def pressed(pin):
    global speed
    speed = 0.15 if speed == 0.5 else 0.5

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    led.on()
    sleep(speed)
    led.off()
    sleep(speed)
