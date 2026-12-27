from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))

while True:
    roms = dat.scan()
    if roms:
        total = 0
        for _ in range(4):
            dat.convert_temp()
            sleep_ms(750)
            total += dat.read_temp(roms[0])
        average = total / 4
        print("Average of 4:", average)
    else:
        print("No sensor")
    sleep(2)
