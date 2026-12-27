from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
buzzer = PWM(Pin(27))
while True:
    freq = 200 + adc.read()
    buzzer.freq(freq)
    buzzer.duty(300)
    sleep(0.05)
