import ubluetooth
import struct
from time import sleep

def advertising_payload(name):
    payload = bytearray()
    payload += struct.pack("BB", len(name) + 1, 0x09) + name.encode()
    return payload

ble = ubluetooth.BLE()
ble.active(True)
ble.gap_advertise(200000, adv_data=advertising_payload("MARK_ESP32"))

while True:
    print("Advertising with name MARK_ESP32")
    sleep(2)
