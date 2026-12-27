from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
while True:
    value = adc.read()
    voltage = value * 3.3 / 4095
    print("V =", voltage)
    sleep(0.4)
