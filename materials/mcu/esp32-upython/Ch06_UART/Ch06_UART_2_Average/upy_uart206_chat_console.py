from machine import UART
from time import sleep

uart = UART(2, baudrate=9600, tx=17, rx=16)
uart.write("Chat ready\r\n")

while True:
    if uart.any():
        line = uart.readline()
        if line:
            uart.write(b"You said: " + line)
    sleep(0.05)
