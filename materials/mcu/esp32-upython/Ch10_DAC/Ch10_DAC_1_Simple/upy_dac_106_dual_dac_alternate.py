from machine import DAC, Pin
from time import sleep

dac1 = DAC(Pin(25))
dac2 = DAC(Pin(26))

while True:
    dac1.write(255)
    dac2.write(0)
    print("DAC1 high, DAC2 low")
    sleep(1)
    dac1.write(0)
    dac2.write(255)
    print("DAC1 low, DAC2 high")
    sleep(1)
