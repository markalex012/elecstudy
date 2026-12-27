from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
leds = [Pin(p, Pin.OUT) for p in (2,4,5,18)]
while True:
    value = adc.read()
    count = value // 1024
    for i, led in enumerate(leds):
        led.value(i <= count)
    sleep(0.05)
