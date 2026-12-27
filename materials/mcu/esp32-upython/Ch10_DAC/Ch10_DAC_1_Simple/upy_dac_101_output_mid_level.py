from machine import DAC, Pin
from time import sleep

dac = DAC(Pin(25))

while True:
    dac.write(128)
    print("DAC on GPIO25 -> 128")
    sleep(2)
