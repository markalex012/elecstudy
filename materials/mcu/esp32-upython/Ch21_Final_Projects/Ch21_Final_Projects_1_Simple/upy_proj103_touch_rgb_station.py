from machine import TouchPad, Pin, PWM
from time import sleep

touch = TouchPad(Pin(4))
red = PWM(Pin(25), freq=1000, duty=0)
threshold = 400

while True:
    if touch.read() < threshold:
        red.duty(512)
        print("Touch detected -> red on")
    else:
        red.duty(0)
    sleep(0.1)
