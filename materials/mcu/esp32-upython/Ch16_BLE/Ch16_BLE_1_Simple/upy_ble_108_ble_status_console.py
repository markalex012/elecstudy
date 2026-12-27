import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

while True:
    print("BLE status OK")
    print("Ready for advertising, scanning, and IRQ demos")
    sleep(2)
