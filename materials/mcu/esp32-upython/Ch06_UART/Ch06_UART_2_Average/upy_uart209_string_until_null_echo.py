from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
buf = b''

while True:
    if uart.any():
        ch = uart.read(1)
        if ch == b'\x00':
            uart.write(buf + b'\x00')
            buf = b''
        elif ch:
            buf += ch
    sleep(0.01)
