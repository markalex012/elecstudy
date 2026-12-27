from machine import Pin, PWM
from time import sleep
r = PWM(Pin(2), freq=1000)
g = PWM(Pin(4), freq=1000)
b = PWM(Pin(5), freq=1000)
colors = [(1023,0,0),(0,1023,0),(0,0,1023),(1023,1023,0),(0,1023,1023),(1023,0,1023)]
while True:
    for cr,cg,cb in colors:
        r.duty(cr); g.duty(cg); b.duty(cb)
        sleep(0.8)
