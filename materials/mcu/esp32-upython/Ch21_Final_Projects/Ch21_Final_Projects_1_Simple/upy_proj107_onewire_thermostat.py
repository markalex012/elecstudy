from machine import Pin
from time import sleep_ms, sleep
import onewire, ds18x20

sensor = ds18x20.DS18X20(onewire.OneWire(Pin(4)))

while True:
    roms = sensor.scan()
    if roms:
        sensor.convert_temp()
        sleep_ms(750)
        temp = sensor.read_temp(roms[0])
        print("Thermostat project temp:", temp)
    sleep(2)
