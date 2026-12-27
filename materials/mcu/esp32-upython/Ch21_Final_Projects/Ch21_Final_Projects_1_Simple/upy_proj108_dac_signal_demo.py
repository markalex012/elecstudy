from machine import DAC, Pin
from time import sleep

dac = DAC(Pin(25))

while True:
    for value in [0, 64, 128, 192, 255]:
        dac.write(value)
        print("DAC value:", value)
        sleep(1)
