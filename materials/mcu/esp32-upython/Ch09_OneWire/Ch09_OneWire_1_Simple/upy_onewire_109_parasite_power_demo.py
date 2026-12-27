from machine import Pin
from time import sleep
import onewire

ow = onewire.OneWire(Pin(4))

while True:
    roms = ow.scan()
    if roms:
        print("Devices found:", len(roms))
        print("Use this file to explain normal power vs parasite power wiring")
    else:
        print("No OneWire devices")
    sleep(3)
