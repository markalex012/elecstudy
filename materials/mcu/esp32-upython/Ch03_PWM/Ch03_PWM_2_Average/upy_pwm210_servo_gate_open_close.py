from machine import Pin, PWM
from time import sleep
servo = PWM(Pin(13), freq=50)
while True:
    servo.duty(25)
    sleep(2)
    servo.duty(128)
    sleep(2)
