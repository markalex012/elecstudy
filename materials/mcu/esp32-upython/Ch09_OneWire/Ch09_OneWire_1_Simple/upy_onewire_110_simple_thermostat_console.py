from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

TARGET = 26
dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))

while True:
    roms = dat.scan()
    if roms:
        dat.convert_temp()
        sleep_ms(750)
        temp = dat.read_temp(roms[0])
        print("Current:", temp)
        if temp < TARGET:
            print("Heater ON")
        else:
            print("Heater OFF")
    else:
        print("No sensor")
    sleep(2)
