from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
led = Pin(2, Pin.OUT)
while True:
    led.value(adc.read() > 2000)
    sleep(0.05)
