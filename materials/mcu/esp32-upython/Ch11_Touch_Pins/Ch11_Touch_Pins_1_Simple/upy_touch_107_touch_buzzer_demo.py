from machine import TouchPad, Pin, PWM
from time import sleep

touch = TouchPad(Pin(4))
buzzer = PWM(Pin(18), freq=1000, duty=0)
threshold = 400

while True:
    if touch.read() < threshold:
        buzzer.duty(512)
        print("Buzz")
    else:
        buzzer.duty(0)
    sleep(0.05)
