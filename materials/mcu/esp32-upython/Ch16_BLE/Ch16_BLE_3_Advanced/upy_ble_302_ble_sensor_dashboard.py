from machine import ADC, Pin
from time import sleep
import ubluetooth

ble = ubluetooth.BLE()
ble.active(True)
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    print("BLE sensor dashboard value:", adc.read())
    sleep(1)
