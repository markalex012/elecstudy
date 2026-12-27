from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    values = [adc.read() for _ in range(5)]
    print("AVG =", sum(values) // 5)
    sleep(0.3)
