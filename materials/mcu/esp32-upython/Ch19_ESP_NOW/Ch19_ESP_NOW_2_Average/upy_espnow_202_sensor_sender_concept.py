from machine import ADC, Pin
from time import sleep

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    value = adc.read()
    packet = "adc={}".format(value)
    print("ESP-NOW sensor packet:", packet)
    sleep(1)
