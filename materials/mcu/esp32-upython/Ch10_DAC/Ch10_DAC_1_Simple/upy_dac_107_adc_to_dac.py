from machine import ADC, Pin, DAC
from time import sleep_ms

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
dac = DAC(Pin(25))

while True:
    raw = adc.read()
    value = raw >> 4
    dac.write(value)
    print("ADC:", raw, "DAC:", value)
    sleep_ms(100)
