from machine import Pin, PWM
from time import sleep
r = PWM(Pin(2), freq=1000)
y = PWM(Pin(4), freq=1000)
g = PWM(Pin(5), freq=1000)
while True:
    r.duty(1023); y.duty(0); g.duty(0); sleep(1.5)
    r.duty(1023); y.duty(500); g.duty(0); sleep(0.6)
    r.duty(0); y.duty(0); g.duty(1023); sleep(1.5)
    r.duty(0); y.duty(500); g.duty(0); sleep(0.6)
