from machine import ADC, Pin
from time import sleep

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    value = adc.read()
    print("WiFi sensor hub value:", value)
    print("Next step: publish via WiFi page or socket")
    sleep(1)
