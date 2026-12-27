from machine import DAC, Pin
from time import sleep

dac_a = DAC(Pin(25))
dac_b = DAC(Pin(26))

levels = [(0, 255), (64, 192), (128, 128), (192, 64), (255, 0)]

while True:
    for a, b in levels:
        dac_a.write(a)
        dac_b.write(b)
        print("DAC A:", a, "DAC B:", b)
        sleep(1)
