from machine import Pin, PWM
from time import sleep
l1 = PWM(Pin(2), freq=1000)
l2 = PWM(Pin(4), freq=1000)
while True:
    for duty in range(0, 1024, 16):
        l1.duty(duty)
        l2.duty(1023 - duty)
        sleep(0.02)
