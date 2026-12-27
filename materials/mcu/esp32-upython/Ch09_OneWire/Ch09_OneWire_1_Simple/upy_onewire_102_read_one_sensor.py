from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

dat = ds18x20.DS18X20(onewire.OneWire(Pin(4)))
roms = dat.scan()

print("Sensors:", roms)

while True:
    if roms:
        dat.convert_temp()
        sleep_ms(750)
        print("Temperature:", dat.read_temp(roms[0]))
    else:
        print("No DS18B20 found")
    sleep(2)
