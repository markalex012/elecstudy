from machine import Pin, PWM
from time import sleep
ena = PWM(Pin(23), freq=1000)
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
in1.on(); in2.off()
while True:
    for duty in (300, 700, 1023):
        ena.duty(duty)
        sleep(2)
