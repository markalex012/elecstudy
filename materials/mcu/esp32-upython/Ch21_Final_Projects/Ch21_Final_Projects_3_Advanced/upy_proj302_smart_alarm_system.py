from machine import ADC, Pin
from time import sleep

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
led = Pin(2, Pin.OUT)

while True:
    value = adc.read()
    if value > 3000:
        led.on()
        print("Alarm project triggered:", value)
    else:
        led.off()
    sleep(1)
