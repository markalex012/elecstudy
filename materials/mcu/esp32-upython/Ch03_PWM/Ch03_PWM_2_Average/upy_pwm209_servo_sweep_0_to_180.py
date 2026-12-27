from machine import Pin, PWM
from time import sleep
servo = PWM(Pin(13), freq=50)
while True:
    for duty in range(25, 129, 2):
        servo.duty(duty)
        sleep(0.05)
    for duty in range(128, 24, -2):
        servo.duty(duty)
        sleep(0.05)
