from machine import ADC, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
led = Pin(2, Pin.OUT)
while True:
    delay_value = 0.05 + adc.read() / 5000
    led.on(); sleep(delay_value)
    led.off(); sleep(delay_value)
