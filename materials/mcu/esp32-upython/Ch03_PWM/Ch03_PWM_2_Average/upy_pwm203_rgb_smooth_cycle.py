from machine import Pin, PWM
from time import sleep
r = PWM(Pin(2), freq=1000)
g = PWM(Pin(4), freq=1000)
b = PWM(Pin(5), freq=1000)
while True:
    for value in range(0,1024,16):
        r.duty(1023-value); g.duty(value); b.duty(0); sleep(0.02)
    for value in range(0,1024,16):
        r.duty(0); g.duty(1023-value); b.duty(value); sleep(0.02)
    for value in range(0,1024,16):
        r.duty(value); g.duty(0); b.duty(1023-value); sleep(0.02)
