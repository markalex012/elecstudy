from time import sleep
import ubluetooth

ble = ubluetooth.BLE()
ble.active(True)

print("UART-style BLE service scaffold")
print("Use this as the bridge from simple advertising to real app communication")

while True:
    sleep(2)
