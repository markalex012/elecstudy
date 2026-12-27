from machine import Pin, PWM
from time import sleep
led = PWM(Pin(2), freq=1000)
while True:
    for duty in range(0, 1024, 16):
        led.duty(duty)
        sleep(0.02)
    for duty in range(1023, -1, -16):
        led.duty(duty)
        sleep(0.02)
