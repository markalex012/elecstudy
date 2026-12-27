from machine import Pin, PWM
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
led = PWM(Pin(2), freq=1000)
levels = [0, 256, 512, 768, 1023]
index = 0

def pressed(pin):
    global index
    index = (index + 1) % len(levels)
    led.duty(levels[index])

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
