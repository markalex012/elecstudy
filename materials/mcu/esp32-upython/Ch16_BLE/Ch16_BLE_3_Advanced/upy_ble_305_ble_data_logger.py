from machine import ADC, Pin
from time import sleep
import ubluetooth

ble = ubluetooth.BLE()
ble.active(True)
adc = ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)

while True:
    value = adc.read()
    with open("ble_log.txt", "a") as f:
        f.write("{}\n".format(value))
    print("BLE data logger wrote:", value)
    sleep(2)
