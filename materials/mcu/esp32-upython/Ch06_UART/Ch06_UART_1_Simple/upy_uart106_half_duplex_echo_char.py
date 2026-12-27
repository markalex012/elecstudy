from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)

while True:
    if uart.any():
        data = uart.read(1)
        uart.write(data)
    sleep(0.05)
