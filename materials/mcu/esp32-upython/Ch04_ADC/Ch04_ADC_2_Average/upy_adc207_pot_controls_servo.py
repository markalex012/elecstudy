from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
servo = PWM(Pin(13), freq=50)
while True:
    value = adc.read()
    duty = 25 + (value * 103) // 4095
    servo.duty(duty)
    sleep(0.05)
