from machine import Pin, PWM
from time import sleep

button = Pin(13, Pin.IN, Pin.PULL_UP)
r = PWM(Pin(2), freq=1000)
g = PWM(Pin(4), freq=1000)
b = PWM(Pin(5), freq=1000)
modes = [(1023,0,0),(0,1023,0),(0,0,1023),(1023,1023,0)]
index = 0

def pressed(pin):
    global index
    index = (index + 1) % len(modes)
    rv, gv, bv = modes[index]
    r.duty(rv); g.duty(gv); b.duty(bv)

button.irq(trigger=Pin.IRQ_FALLING, handler=pressed)

while True:
    sleep(1)
