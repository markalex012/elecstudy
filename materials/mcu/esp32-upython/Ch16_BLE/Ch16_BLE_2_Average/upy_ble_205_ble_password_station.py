from time import sleep
import ubluetooth

ble = ubluetooth.BLE()
ble.active(True)
password = "1234"

while True:
    print("BLE password station scaffold")
    print("Expected password:", password)
    sleep(2)
