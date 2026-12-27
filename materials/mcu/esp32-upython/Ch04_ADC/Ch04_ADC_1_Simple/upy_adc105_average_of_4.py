from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    values = [adc.read() for _ in range(4)]
    print(sum(values) // 4)
    sleep(0.4)
