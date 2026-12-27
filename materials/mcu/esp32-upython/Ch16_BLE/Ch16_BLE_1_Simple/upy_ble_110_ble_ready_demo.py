import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

while True:
    print("ESP32 BLE lesson ready")
    sleep(2)
