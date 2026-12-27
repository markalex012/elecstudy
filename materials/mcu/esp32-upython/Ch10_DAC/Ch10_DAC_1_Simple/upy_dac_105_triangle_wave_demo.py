from machine import DAC, Pin
from time import sleep_ms

dac = DAC(Pin(25))

while True:
    for value in range(0, 256, 8):
        dac.write(value)
        sleep_ms(20)
    for value in range(255, -1, -8):
        dac.write(value)
        sleep_ms(20)
