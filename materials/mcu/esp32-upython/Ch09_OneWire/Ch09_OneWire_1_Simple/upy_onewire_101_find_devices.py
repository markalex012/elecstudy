from machine import Pin
from time import sleep
import onewire

ow = onewire.OneWire(Pin(4))

while True:
    roms = ow.scan()
    print("Found OneWire devices:", len(roms))
    for rom in roms:
        print(rom)
    sleep(2)
