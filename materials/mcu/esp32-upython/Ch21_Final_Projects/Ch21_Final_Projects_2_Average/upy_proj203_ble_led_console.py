from machine import Pin
from time import sleep

led = Pin(2, Pin.OUT)

while True:
    led.value(not led.value())
    print("BLE LED console project")
    print("Next step: attach BLE command path")
    sleep(1)
