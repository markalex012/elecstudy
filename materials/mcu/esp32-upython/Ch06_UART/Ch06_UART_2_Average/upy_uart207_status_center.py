from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)

while True:
    uart.write("STATUS|TEMP=25|MODE=1\r\n")
    sleep(1)
