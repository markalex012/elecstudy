from machine import DAC, Pin
from time import sleep

dac = DAC(Pin(25))

while True:
    dac.write(0)
    print("DAC low")
    sleep(1)
    dac.write(255)
    print("DAC high")
    sleep(1)
