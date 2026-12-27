import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

def irq(event, data):
    print("BLE event:", event, "data:", data)

ble.irq(irq)

while True:
    print("Waiting for BLE events...")
    sleep(2)
