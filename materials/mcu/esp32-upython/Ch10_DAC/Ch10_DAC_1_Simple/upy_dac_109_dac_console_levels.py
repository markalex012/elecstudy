from machine import DAC, Pin
from time import sleep

dac = DAC(Pin(25))

for value in [0, 32, 64, 96, 128, 160, 192, 224, 255]:
    dac.write(value)
    print("Set DAC level to", value)
    sleep(1)
