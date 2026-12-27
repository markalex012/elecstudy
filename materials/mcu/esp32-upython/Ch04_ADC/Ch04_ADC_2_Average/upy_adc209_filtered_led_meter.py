from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
led = PWM(Pin(2), freq=1000)
while True:
    values = [adc.read() for _ in range(10)]
    values.sort()
    avg = sum(values[1:-1]) // 8
    led.duty(avg // 4)
    sleep(0.05)
