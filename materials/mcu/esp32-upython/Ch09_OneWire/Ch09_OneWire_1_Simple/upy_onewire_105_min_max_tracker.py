from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))
minimum = None
maximum = None

while True:
    roms = dat.scan()
    if roms:
        dat.convert_temp()
        sleep_ms(750)
        temp = dat.read_temp(roms[0])
        if minimum is None or temp < minimum:
            minimum = temp
        if maximum is None or temp > maximum:
            maximum = temp
        print("Temp:", temp, "Min:", minimum, "Max:", maximum)
    else:
        print("No sensor")
    sleep(2)
