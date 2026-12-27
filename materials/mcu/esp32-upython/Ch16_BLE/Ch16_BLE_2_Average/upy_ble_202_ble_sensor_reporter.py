from machine import ADC, Pin
from time import sleep
import ubluetooth

adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
ble = ubluetooth.BLE()
ble.active(True)

while True:
    value = adc.read()
    print("BLE sensor reporter value:", value)
    sleep(1)
