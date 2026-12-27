from machine import Pin
from time import sleep
import ubluetooth

led = Pin(2, Pin.OUT)
ble = ubluetooth.BLE()
ble.active(True)

print("BLE LED control lesson")
print("Use advertising plus a simple characteristic in the next step")

while True:
    led.value(not led.value())
    print("LED state:", led.value())
    sleep(1)
