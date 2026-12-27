from machine import Pin, PWM
from time import sleep
led = PWM(Pin(2), freq=1000)
while True:
    for duty in (0, 256, 512, 1023):
        led.duty(duty)
        sleep(0.7)
