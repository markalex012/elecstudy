from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
r = PWM(Pin(2), freq=1000)
g = PWM(Pin(4), freq=1000)
b = PWM(Pin(5), freq=1000)
while True:
    value = adc.read() // 4
    r.duty(value)
    g.duty(1023 - value)
    b.duty(value // 2)
    sleep(0.05)
