from machine import PWM, Pin
from time import sleep

servo = PWM(Pin(18), freq=50, duty=40)

while True:
    for duty in [25, 40, 75, 115]:
        servo.duty(duty)
        print("Web servo station duty:", duty)
        print("Next step: expose this through a tiny web page")
        sleep(2)
