import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)
ble.gap_advertise(100000)

while True:
    print("Simple BLE beacon concept active")
    sleep(2)
