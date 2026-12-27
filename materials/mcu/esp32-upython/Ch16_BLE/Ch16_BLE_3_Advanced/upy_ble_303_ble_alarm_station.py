from machine import ADC, Pin
from time import sleep
import ubluetooth

ble = ubluetooth.BLE()
ble.active(True)
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    value = adc.read()
    if value > 3000:
        print("BLE alarm station ALERT:", value)
    else:
        print("BLE alarm station normal:", value)
    sleep(1)
