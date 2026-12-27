import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

while True:
    print("BLE remote status board")
    print("Status: online")
    sleep(2)
