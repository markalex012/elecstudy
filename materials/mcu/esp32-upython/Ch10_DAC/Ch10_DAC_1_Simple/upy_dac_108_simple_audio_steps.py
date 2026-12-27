from machine import DAC, Pin
from time import sleep_ms

dac = DAC(Pin(25))
pattern = [0, 255, 0, 255, 128, 0, 128, 255]

while True:
    for value in pattern:
        dac.write(value)
        sleep_ms(10)
