from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
min_val = 4095
max_val = 0
while True:
    value = adc.read()
    if value < min_val:
        min_val = value
    if value > max_val:
        max_val = value
    print("min", min_val, "max", max_val)
    sleep(0.3)
