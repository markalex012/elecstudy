from machine import Pin, PWM
from time import sleep
l1 = PWM(Pin(2), freq=1000)
l2 = PWM(Pin(4), freq=1000)
while True:
    l1.duty(900); l2.duty(100); sleep(0.4)
    l1.duty(100); l2.duty(900); sleep(0.4)
