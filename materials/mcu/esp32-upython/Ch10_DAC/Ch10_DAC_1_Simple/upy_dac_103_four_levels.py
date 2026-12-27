from machine import DAC, Pin
from time import sleep

dac = DAC(Pin(25))
levels = [0, 64, 128, 255]

while True:
    for level in levels:
        dac.write(level)
        print("DAC level:", level)
        sleep(1)
