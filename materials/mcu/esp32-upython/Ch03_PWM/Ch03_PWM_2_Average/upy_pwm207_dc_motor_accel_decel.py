from machine import Pin, PWM
from time import sleep
ena = PWM(Pin(23), freq=1000)
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
in1.on(); in2.off()
while True:
    for duty in range(0, 1024, 32):
        ena.duty(duty)
        sleep(0.05)
    for duty in range(1023, -1, -32):
        ena.duty(duty)
        sleep(0.05)
