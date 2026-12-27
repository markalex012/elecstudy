from machine import Pin
from time import sleep
import onewire

ow = onewire.OneWire(Pin(4))

while True:
    roms = ow.scan()
    for index, rom in enumerate(roms):
        print("Device", index, "ROM:", rom)
    if not roms:
        print("No OneWire devices")
    sleep(3)
