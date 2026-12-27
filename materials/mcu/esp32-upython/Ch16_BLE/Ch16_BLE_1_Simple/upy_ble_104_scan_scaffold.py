import ubluetooth
from time import sleep

_IRQ_SCAN_RESULT = 5
_IRQ_SCAN_DONE = 6

ble = ubluetooth.BLE()
ble.active(True)

def irq(event, data):
    if event == _IRQ_SCAN_RESULT:
        addr_type, addr, adv_type, rssi, adv_data = data
        print("Found device RSSI:", rssi)
    elif event == _IRQ_SCAN_DONE:
        print("Scan finished")

ble.irq(irq)
ble.gap_scan(5000, 30000, 30000)

while True:
    sleep(2)
