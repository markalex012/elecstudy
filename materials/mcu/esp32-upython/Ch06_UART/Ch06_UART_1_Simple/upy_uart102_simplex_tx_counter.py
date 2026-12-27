from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
count = 0

while True:
    uart.write("Count = %d\r\n" % count)
    count += 1
    sleep(1)
