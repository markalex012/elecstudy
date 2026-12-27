from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    values = [adc.read() for _ in range(10)]
    values.sort()
    mid = values[1:-1]
    print(sum(mid) // len(mid))
    sleep(0.5)
