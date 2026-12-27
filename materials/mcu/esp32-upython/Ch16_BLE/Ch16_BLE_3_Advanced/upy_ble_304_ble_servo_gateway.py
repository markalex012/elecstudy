from machine import PWM, Pin
from time import sleep
import ubluetooth

servo = PWM(Pin(18), freq=50, duty=40)
ble = ubluetooth.BLE()
ble.active(True)

for duty in [25, 40, 75, 115]:
    servo.duty(duty)
    print("BLE servo gateway duty:", duty)
    sleep(2)
