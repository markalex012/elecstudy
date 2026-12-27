import ubluetooth
import struct
from time import sleep

def payload(name):
    return struct.pack("BB", len(name) + 1, 0x09) + name.encode()

ble = ubluetooth.BLE()
ble.active(True)

names = ["MARK_1", "MARK_2", "MIKE_3"]
index = 0

while True:
    current = names[index]
    ble.gap_advertise(200000, adv_data=payload(current))
    print("Advertising as", current)
    index = (index + 1) % len(names)
    sleep(3)
