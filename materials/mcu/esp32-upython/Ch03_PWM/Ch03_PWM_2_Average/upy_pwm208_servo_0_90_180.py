from machine import Pin, PWM
from time import sleep
servo = PWM(Pin(13), freq=50)
while True:
    for duty in (25, 77, 128):
        servo.duty(duty)
        sleep(1.5)
