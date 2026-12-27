from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
led = PWM(Pin(2), freq=1000)
while True:
    led.duty(adc.read() // 4)
    sleep(0.05)
