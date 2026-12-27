from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    value = adc.read()
    bars = value // 256
    print("#" * bars)
    sleep(0.2)
