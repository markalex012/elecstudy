import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

while True:
    print("BLE active:", ble.active())
    sleep(2)
