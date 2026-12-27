from machine import Pin, PWM
from time import sleep
import urandom
led = PWM(Pin(2), freq=500)
while True:
    led.duty(400 + urandom.getrandbits(8))
    sleep(0.05)
