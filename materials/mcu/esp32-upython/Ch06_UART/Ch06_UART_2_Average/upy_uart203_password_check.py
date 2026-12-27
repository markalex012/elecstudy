from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
password = b'1234'
uart.write("Enter password\r\n")

while True:
    if uart.any():
        line = uart.readline()
        if line:
            uart.write(b"OK\r\n" if line.strip() == password else b"WRONG\r\n")
    sleep(0.05)
