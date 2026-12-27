from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
leds = [Pin(2, Pin.OUT), Pin(4, Pin.OUT), Pin(5, Pin.OUT)]
while True:
    value = adc.read()
    leds[0].value(value < 1365)
    leds[1].value(1365 <= value < 2730)
    leds[2].value(value >= 2730)
    sleep(0.1)
