import ubluetooth
from time import sleep

ble = ubluetooth.BLE()
ble.active(True)

def irq(event, data):
    print("Event:", event)

ble.irq(irq)

while True:
    sleep(2)
