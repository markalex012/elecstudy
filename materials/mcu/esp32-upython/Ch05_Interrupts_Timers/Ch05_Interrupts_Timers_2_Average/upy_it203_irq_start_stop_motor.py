from machine import Pin, PWM
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
ena = PWM(Pin(23), freq=1000)
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
in1.on(); in2.off()
running = False

def pressed(pin):
    global running
    running = not running
    ena.duty(800 if running else 0)

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
