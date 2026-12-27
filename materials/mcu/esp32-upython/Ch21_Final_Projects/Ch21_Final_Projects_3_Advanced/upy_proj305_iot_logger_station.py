from machine import ADC, Pin
from time import sleep

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    value = adc.read()
    with open("iot_log.txt", "a") as f:
        f.write("{}\n".format(value))
    print("IoT logger wrote:", value)
    sleep(2)
