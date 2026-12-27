from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    values = [adc.read() for _ in range(10)]
    print(sum(values) // 10)
    sleep(0.5)
