from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))

while True:
    roms = dat.scan()
    if roms:
        dat.convert_temp()
        sleep_ms(750)
        for rom in roms:
            print("ROM:", rom, "Temp:", dat.read_temp(rom))
    else:
        print("No sensors found")
    sleep(2)
