from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)

while True:
    if uart.any():
        data = uart.read()
        print("UART panel got:", data)
    sleep(0.1)
