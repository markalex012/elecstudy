import ubluetooth
from ubinascii import hexlify
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

while True:
    print("BLE config ready")
    print("Use scan results to inspect peer addresses in class")
    sleep(2)
