from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
count = 0
run = True

while True:
    if uart.any():
        data = uart.read(1)
        if data == b's':
            run = False
        elif data == b'g':
            run = True
    if run:
        uart.write("Counter %d\r\n" % count)
        count += 1
    sleep(0.5)
