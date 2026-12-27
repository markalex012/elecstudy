from machine import Pin, PWM
from time import sleep
import urandom
leds = [PWM(Pin(p), freq=800) for p in (2,4,5)]
while True:
    for led in leds:
        led.duty(urandom.getrandbits(10))
    sleep(0.1)
