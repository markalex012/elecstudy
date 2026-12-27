from machine import PWM, Pin
from time import sleep
import ubluetooth

red = PWM(Pin(25), freq=1000, duty=0)
green = PWM(Pin(26), freq=1000, duty=0)
blue = PWM(Pin(27), freq=1000, duty=0)
ble = ubluetooth.BLE()
ble.active(True)

colors = [(512, 0, 0), (0, 512, 0), (0, 0, 512), (512, 512, 0)]

while True:
    for r, g, b in colors:
        red.duty(r)
        green.duty(g)
        blue.duty(b)
        print("RGB:", r, g, b)
        sleep(2)
