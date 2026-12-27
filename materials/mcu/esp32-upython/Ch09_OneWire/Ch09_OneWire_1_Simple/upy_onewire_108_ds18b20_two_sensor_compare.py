from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))

while True:
    roms = dat.scan()
    if len(roms) >= 2:
        dat.convert_temp()
        sleep_ms(750)
        t1 = dat.read_temp(roms[0])
        t2 = dat.read_temp(roms[1])
        print("T1:", t1, "T2:", t2, "Difference:", t1 - t2)
    else:
        print("Need at least 2 sensors")
    sleep(2)
