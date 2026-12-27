from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
uart.write("Commands: a b c\r\n")

while True:
    if uart.any():
        data = uart.read(1)
        if data == b'a':
            uart.write("Mode A\r\n")
        elif data == b'b':
            uart.write("Mode B\r\n")
        elif data == b'c':
            uart.write("Mode C\r\n")
    sleep(0.05)
