from machine import ADC, PWM, Pin
from time import sleep
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
ena = PWM(Pin(23), freq=1000)
in1 = Pin(18, Pin.OUT)
in2 = Pin(19, Pin.OUT)
in1.on(); in2.off()
while True:
    ena.duty(adc.read() // 4)
    sleep(0.05)
