import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

print("BLE multi-service concept")
print("Service 1: sensor values")
print("Service 2: LED control")
print("Service 3: device status")

while True:
    sleep(2)
